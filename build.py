import base64
import io
import json
import re
import shutil
import subprocess
import time
import urllib.request
from datetime import date, datetime
from pathlib import Path
from urllib.parse import quote

### Config ###
rootDir = Path(__file__).resolve().parent    # 專案根目錄
srcDir = rootDir / "solutions"
outDir = rootDir / "content" / "solutions"
docSections = ["notes", "contests"]    # 筆記與心得：<區>/<分類>/<檔名>.md，分類只有一層
dataDir = rootDir / "data"
staticDir = rootDir / "static"
githubUser = "294Ryan"    # 網站圖示用此帳號的 GitHub 頭像
codeExts = [".cpp", ".py", ".c"]
srcExts = {".md", ".cpp", ".py", ".c"}
zjPattern = re.compile(r"^([a-z]\d{3})-([^-]+)(?:-(.+))?$")    # 題名不含 -，其後皆為尾綴
lcPattern = re.compile(r"^(\d{4})-(.+?)(?:--(.+))?$")    # 題名以 - 連接，尾綴以 -- 分隔
importTag = "[import]"    # 提交訊息含此標記則不計入動態牆
newPostDays = 7
newPostCount = 3
tagLine = re.compile(r"^\s*(?://|#|<!--)\s*#?\s*tags?\s*:\s*(.*?)\s*(?:-->)?\s*$", re.I)    # 標籤行：// tags: a, b（.py 用 #、.md 用 <!-- tags: a, b -->）
tagScanLines = 10    # 只在檔案開頭幾行找標籤行

### Parse ###
def parseStem(stem):
    m = zjPattern.match(stem)
    if m:
        pid, name, ver = m.groups()
        return "ZeroJudge", pid, name, f"https://zerojudge.tw/ShowProblem?problemid={pid}", ver or ""
    m = lcPattern.match(stem)
    if m:
        pid, name, ver = m.groups()
        title = " ".join(w.capitalize() for w in name.split("-"))
        return "LeetCode", pid, title, f"https://leetcode.com/problems/{name}/", ver or ""
    return None

def slugPart(s):
    return re.sub(r"\s+", "-", s.strip()).lower()    # 與 Hugo 網址規則一致：小寫、空白轉 -

def splitTitle(text, fallback):
    """第一個非空行是 # 標題就當標題並從內文移除，否則用 fallback"""
    lines = text.splitlines(keepends=True)
    for i, line in enumerate(lines):
        if line.strip():
            m = re.match(r"^#[ \t]+(.+?)(?:[ \t]+#+)?[ \t]*$", line.rstrip("\r\n"))
            if m:
                return m.group(1), "".join(lines[:i] + lines[i + 1:])
            break
    return fallback, text

def fixAssetPaths(text, stem):
    """md 內 `檔名/圖.png` 的相對路徑，改成頁面資料夾內的 `圖.png`"""
    names = "|".join(re.escape(n) for n in {stem, quote(stem)})
    return re.sub(r"(\]\(<?|src=[\"'])(?:\./)?(?:" + names + ")/", r"\1", text)

### Tags ###
def readText(path):
    with open(path, encoding="utf-8", newline="") as f:
        return f.read()

def writeText(path, text):
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write(text)

def extractTags(text):
    """回傳 (標籤清單, 移除標籤行後的文字)；標籤以逗號分隔，開頭的 # 可省略"""
    tags, kept = [], []
    for i, line in enumerate(text.splitlines(keepends=True)):
        m = tagLine.match(line) if i < tagScanLines else None
        if m:    # 開頭幾行內的每個標籤行都收集並移除
            tags += [t.strip().lstrip("#").strip() for t in re.split(r"[,，、]", m.group(1))]
        else:
            kept.append(line)
    return [t for t in tags if t], "".join(kept)

### Git ###
def readGitHistory():
    cmd = ["git", "-c", "core.quotepath=off", "log", "--name-status", "--format=%x01%at%x01%aI%x01%s", "--", "solutions", *docSections]
    try:
        out = subprocess.run(cmd, cwd=rootDir, capture_output=True, encoding="utf-8", check=True).stdout
    except (subprocess.CalledProcessError, FileNotFoundError):
        print("warn: 讀不到 git 歷史，日期改用檔案修改時間")
        return []
    events = []    # (epoch, 日期, 提交訊息, 狀態, 路徑)
    epoch = day = subject = None
    for line in out.splitlines():
        if line.startswith("\x01"):
            parts = line.split("\x01")
            epoch, day, subject = int(parts[1]), parts[2][:10], parts[3]
        elif line.strip():
            cols = line.split("\t")
            if cols[0][0] in "AM":    # 刪除與改名不計
                events.append((epoch, day, subject, cols[0][0], cols[-1]))
    return events

### Scan ###
groups = {}    # (資料夾, 檔名不含副檔名) -> {副檔名: 路徑}
for path in sorted(srcDir.rglob("*")):
    if path.is_file() and path.suffix in srcExts:
        groups.setdefault((path.parent, path.stem), {})[path.suffix] = path

### Collect ###
pages = []
seen = set()
for (folder, stem), files in groups.items():
    info = parseStem(stem)
    if info is None:
        print(f"skip (檔名不符規則): {stem}")
        continue
    platform, pid, title, url, ver = info
    if ver:
        title += f" {ver}"
    slug = f"{pid}-{ver}" if ver else pid    # 題號（加版本）即 slug
    pagePath = f"/solutions/{platform.lower()}/{slug}/"
    if pagePath in seen:
        print(f"skip (題號與版本重複): {stem}")
        continue
    seen.add(pagePath)
    pages.append({"section": "solutions", "platform": platform, "pid": pid, "title": title, "url": url, "path": pagePath, "files": files, "assets": folder / stem})    # assets：同名資料夾放圖片

for sec in docSections:
    for path in sorted((rootDir / sec).rglob("*.md")):
        rel = path.relative_to(rootDir / sec)
        if len(rel.parts) != 2:
            print(f"skip (需為 {sec}/<分類>/<檔名>.md): {sec}/{rel.as_posix()}")
            continue
        category = rel.parts[0]
        pagePath = f"/{sec}/{slugPart(category)}/{slugPart(path.stem)}/"
        if pagePath in seen:
            print(f"skip (網址重複): {sec}/{rel.as_posix()}")
            continue
        seen.add(pagePath)
        pages.append({"section": sec, "platform": category, "pid": "", "title": path.stem, "url": "", "path": pagePath,
                      "files": {".md": path}, "assets": path.parent / path.stem})    # assets：同名資料夾放圖片

### Dates ###
pathToPage = {}    # git 相對路徑 -> 頁面
for page in pages:
    page["times"] = []
    for p in page["files"].values():
        pathToPage[p.relative_to(rootDir).as_posix()] = page

heat = {}    # 日期 -> {檔案路徑: 分數}
for epoch, day, subject, status, rel in readGitHistory():
    page = pathToPage.get(rel)
    if page is None:
        continue    # README、被 skip 的檔案等不計
    page["times"].append((epoch, day))
    if importTag in subject:
        continue
    dayFiles = heat.setdefault(day, {})
    dayFiles[rel] = max(dayFiles.get(rel, 0), 2 if status == "A" else 1)    # 同檔同日取最高

for page in pages:
    if page["times"]:
        page["uploadEpoch"], page["uploadDay"] = min(page["times"])
        page["editDay"] = max(page["times"])[1]
    else:    # 尚未 commit，暫用檔案修改時間
        mtime = max(p.stat().st_mtime for p in page["files"].values())
        page["uploadEpoch"] = mtime
        page["uploadDay"] = page["editDay"] = datetime.fromtimestamp(mtime).date().isoformat()

### Generate ###
shutil.rmtree(outDir, ignore_errors=True)
for sec in docSections:    # 只清掉產生的分類資料夾，保留 content/<區>/_index.md
    secOut = rootDir / "content" / sec
    if secOut.is_dir():
        for d in [d for d in secOut.iterdir() if d.is_dir()]:
            shutil.rmtree(d)
for page in pages:
    files = page["files"]
    pageDir = rootDir / "content" / page["path"].strip("/")
    pageDir.mkdir(parents=True)
    texts = {}    # 副檔名 -> 移除標籤行後的內容
    page["tags"] = []
    for ext in sorted(files):
        found, texts[ext] = extractTags(readText(files[ext]))
        for t in found:
            if t.lower() not in [x.lower() for x in page["tags"]]:    # 標籤不分大小寫去重，保留先出現的寫法
                page["tags"].append(t)
    isDoc = page["section"] != "solutions"
    if isDoc:
        page["title"], texts[".md"] = splitTitle(texts[".md"], page["title"])
    if ".md" in texts:
        texts[".md"] = fixAssetPaths(texts[".md"], page["assets"].name)
    if page["assets"].is_dir():
        shutil.copytree(page["assets"], pageDir, dirs_exist_ok=True)    # 圖片等附件；index.md 與程式碼之後寫入，不會被蓋掉
    parts = [
        "---",
        f"title: {json.dumps(page['title'], ensure_ascii=False)}",
        f"platform: {json.dumps(page['platform'])}",
        f"problemId: {json.dumps(page['pid'])}",
        f"problemUrl: {json.dumps(page['url'])}",
        f"date: {page['uploadDay']}",
        f"lastmod: {page['editDay']}",
        "---",
        "",
    ]
    if isDoc:
        parts = [p for p in parts if not p.startswith(("problemId:", "problemUrl:"))]
    if page["tags"]:
        parts.insert(-2, f"tags: {json.dumps(page['tags'], ensure_ascii=False)}")
    if ".md" in files:
        parts += [texts[".md"].strip(), ""]
    (pageDir / "index.md").write_text("\n".join(parts), encoding="utf-8")
    for ext in codeExts:
        if ext in files:
            writeText(pageDir / f"code{ext}", texts[ext])    # 程式碼由版型讀取並高亮（已移除標籤行）

### Data ###
dataDir.mkdir(exist_ok=True)
titleOf = {page["path"]: page["title"] for page in pages}

counts = {}
solved = [p for p in pages if p["section"] == "solutions"]    # 統計只算解題，筆記與心得不計
for page in solved:
    counts[page["platform"]] = counts.get(page["platform"], 0) + 1    # 不去重，每個版本各算一題
stats = {"platforms": [{"name": k, "count": v} for k, v in sorted(counts.items(), key=lambda x: -x[1])], "total": len(solved)}

heatOut = {}
for day, dayFiles in sorted(heat.items()):
    kinds = {}    # 頁面 -> 當天最高分，明細每頁只列一行
    for rel, score in dayFiles.items():
        pagePath = pathToPage[rel]["path"]
        kinds[pagePath] = max(kinds.get(pagePath, 0), score)
    items = sorted(kinds.items(), key=lambda x: (-x[1], titleOf[x[0]]))
    heatOut[day] = {
        "score": sum(dayFiles.values()),
        "items": [{"title": titleOf[k], "type": "Added" if v == 2 else "Edited", "path": k} for k, v in items],
    }

today = date.today()
recent = [p for p in pages if (today - date.fromisoformat(p["uploadDay"])).days <= newPostDays]
recent.sort(key=lambda p: p["uploadEpoch"], reverse=True)
newPosts = [{"title": p["title"], "path": p["path"], "date": p["uploadDay"]} for p in recent[:newPostCount]]

for name, data in [("stats", stats), ("heatmap", heatOut), ("newPosts", newPosts)]:
    (dataDir / f"{name}.json").write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")

staticDir.mkdir(exist_ok=True)
search = [{"title": p["title"], "path": p["path"], "platform": p["platform"], "id": p["pid"], "tags": p["tags"], "date": int(p["uploadEpoch"])} for p in pages]
(staticDir / "search.json").write_text(json.dumps(search, ensure_ascii=False), encoding="utf-8")    # 頁首搜尋用

### Favicon ###
faviconPngs = {"favicon-16x16.png": 16, "favicon-32x32.png": 32, "apple-touch-icon.png": 180,
               "android-chrome-192x192.png": 192, "android-chrome-512x512.png": 512}    # 檔名與 Hextra 預設相同，才能覆蓋主題的圖示

def makeFavicons(data):
    from PIL import Image, ImageDraw
    img = Image.open(io.BytesIO(data)).convert("RGBA")
    mask = Image.new("L", (img.width * 4, img.height * 4), 0)
    ImageDraw.Draw(mask).ellipse((0, 0, mask.width - 1, mask.height - 1), fill=255)
    rounded = img.copy()
    rounded.putalpha(mask.resize(img.size, Image.LANCZOS))    # 圓形裁切；放大 4 倍再縮小，邊緣才平滑
    staticDir.mkdir(exist_ok=True)
    for name, size in faviconPngs.items():
        src = rounded if name.startswith("favicon-") else img    # 手機主畫面圖示保持方形，系統會自己裁切，透明處會變黑
        src.resize((size, size), Image.LANCZOS).save(staticDir / name, "PNG")
    rounded.save(staticDir / "favicon.ico", sizes=[(16, 16), (32, 32), (48, 48)])
    buf = io.BytesIO()
    rounded.resize((128, 128), Image.LANCZOS).save(buf, "PNG")
    b64 = base64.b64encode(buf.getvalue()).decode()
    svg = (f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" viewBox="0 0 128 128">'
           f'<image width="128" height="128" href="data:image/png;base64,{b64}" xlink:href="data:image/png;base64,{b64}"/></svg>')
    for name in ("favicon.svg", "favicon-dark.svg"):    # Hextra 優先用 svg，必須一併覆蓋
        (staticDir / name).write_text(svg, encoding="utf-8")

def buildFavicons():
    ico = staticDir / "favicon.ico"
    if ico.exists() and time.time() - ico.stat().st_mtime < 86400:
        return    # 一天內抓過就不重抓
    try:
        req = urllib.request.Request(f"https://github.com/{githubUser}.png?size=512", headers={"User-Agent": "cp-notes-build"})
        with urllib.request.urlopen(req, timeout=15) as r:
            makeFavicons(r.read())
        print("favicon updated")
    except Exception as e:
        print(f"skip favicon（沿用主題預設或舊圖示）: {e}")    # 沒網路或沒裝 Pillow 都不影響建置

buildFavicons()
print(f"done: {len(pages)} pages")