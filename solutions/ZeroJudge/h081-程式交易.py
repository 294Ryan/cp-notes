N, D = map(int, input().split())
datas = list(map(int, input().split()))
lastSell = 0
total = 0
for i in range(N):
    if i == 0:
        isHave = True
        nowHave = datas[0]
        continue

    now = datas[i]
    if isHave:
        if now >= nowHave + D:
            total += now - nowHave
            isHave = False
            lastSell = now
            continue
    else:
        if now <= lastSell - D:
            isHave = True
            nowHave = now
            continue

print(total)