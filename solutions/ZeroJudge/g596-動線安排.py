M, N, H = map(int, input().split())
dos = [list(map(int, input().split())) for i in range(H)]
DIRECTIONS = [(-1, 0), (1, 0), (0, -1), (0, 1)]  # 上下左右
_map = [[0] * N for _ in range(M)]
maximumArea = 0

def clear_line_through(r, c):
    """清除經過 (r,c) 的所有線段（不動木樁）"""
    val = _map[r][c]
    if val == 0 or val == 1:
        return
    # 判斷有哪些方向的線
    has_vertical = val in (3, 4)    # 直線（上下方向）
    has_horizontal = val in (2, 4)  # 橫線（左右方向）
    
    if has_vertical:
        for dy, dx in [(-1, 0), (1, 0)]:
            d = 1
            while True:
                ny, nx = r + dy * d, c + dx * d
                if not (0 <= ny < M and 0 <= nx < N):
                    break
                if _map[ny][nx] == 1:
                    break
                if _map[ny][nx] == 3:
                    _map[ny][nx] = 0
                elif _map[ny][nx] == 4:
                    _map[ny][nx] = 2
                d += 1
    
    if has_horizontal:
        for dy, dx in [(0, -1), (0, 1)]:
            d = 1
            while True:
                ny, nx = r + dy * d, c + dx * d
                if not (0 <= ny < M and 0 <= nx < N):
                    break
                if _map[ny][nx] == 1:
                    break
                if _map[ny][nx] == 2:
                    _map[ny][nx] = 0
                elif _map[ny][nx] == 4:
                    _map[ny][nx] = 3
                d += 1
    
    _map[r][c] = 0  # 清除本格線（之後會設為木樁）

for do in dos:
    R, C, T = do
    if T == 0:
        # 若此格有線，先清除
        if _map[R][C] != 0:
            clear_line_through(R, C)
        _map[R][C] = 1
        
        # 四個方向各自獨立找最近木樁並連線
        nowDire = 0
        for dy, dx in DIRECTIONS:
            nowDire += 1
            counter = 0
            while True:
                counter += 1
                ny, nx = R + dy * counter, C + dx * counter
                if not (0 <= ny < M and 0 <= nx < N):
                    break
                if _map[ny][nx] == 1:
                    # 找到最近木樁，連線
                    for d in range(1, counter):
                        sy, sx = R + dy * d, C + dx * d
                        if _map[sy][sx] == 0:
                            _map[sy][sx] = 3 if nowDire <= 2 else 2
                        elif _map[sy][sx] in (2, 3):
                            _map[sy][sx] = 4
                    break
    else:
        # 移除木樁：清除四個方向的線
        _map[R][C] = 0
        nowDire = 0
        for dy, dx in DIRECTIONS:
            nowDire += 1
            counter = 0
            while True:
                counter += 1
                ny, nx = R + dy * counter, C + dx * counter
                if not (0 <= ny < M and 0 <= nx < N):
                    break
                if _map[ny][nx] == 0:
                    break
                elif _map[ny][nx] == 1:
                    break
                elif _map[ny][nx] == 2:
                    if nowDire >= 3:
                        _map[ny][nx] = 0
                    else:
                        break
                elif _map[ny][nx] == 3:
                    if nowDire <= 2:
                        _map[ny][nx] = 0
                    else:
                        break
                elif _map[ny][nx] == 4:
                    if nowDire <= 2:
                        _map[ny][nx] = 2
                    else:
                        _map[ny][nx] = 3

    count = sum(1 for i in range(M) for j in range(N) if _map[i][j] != 0)
    maximumArea = max(maximumArea, count)

print(maximumArea)
count = sum(1 for i in range(M) for j in range(N) if _map[i][j] != 0)
print(count)
