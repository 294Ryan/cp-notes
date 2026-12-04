N, M = map(int, input().split())
Ss = list(map(int, input().split()))
Ts = list(map(int, input().split()))
IDs = list(map(int, input().split()))
# 根據初始排列順序建立玩家 用 ID 當索引取值
players = []
for idx in IDs:
    players.append([Ss[idx-1], Ts[idx-1], idx, 0])

while True:
    if len(players) == 1:
        break
    
    winners = []
    losers = []
    
    for i in range(0, len(players), 2):
        try:
            p1 = players[i]
            p2 = players[i + 1]
            a, b, _, __ = p1
            c, d, _, __ = p2

            if a * b >= c * d:
                # p1 贏
                p1[0] = a + c * d // (2 * b)
                p1[1] = b + c * d // (2 * a)
                p2[0] = c + c // 2
                p2[1] = d + d // 2
                p2[3] += 1
                winners.append(p1)
                if p2[3] >= M:
                    pass # p2淘汰
                else:
                    losers.append(p2)

            else:
                # p2 贏
                p2[0] = c + a * b // (2 * d)
                p2[1] = d + a * b // (2 * c)
                p1[0] = a + a // 2
                p1[1] = b + b // 2
                p1[3] += 1
                winners.append(p2)
                if p1[3] >= M:
                    pass # p1淘汰
                else:
                    losers.append(p1)
        except IndexError:
            winners.append(players[-1])
    
    players = winners + losers

print(players[0][2])
