N, M, K = map(int, input().split())
datas = [list(map(int, input().split())) for i in range(K)]
_map = [ [ [] for i in range(N)] for i in range(M)]    

for R, C, _, __ in datas:
    _map[C][R].append(1)

while True:
    activeKings = 0
    for i in range(K):
        if datas[i][0] != -1:
            activeKings += 1
            
    if activeKings == 0:
        break

    bombPlaces = []

    for i in range(K):
        R, C, S, T = datas[i]
        if R == -1:
            continue
            
        nx, ny = R + S, C + T
        
        _map[C][R].remove(1)
        bombPlaces.append((C, R))
        
        if 0 <= nx < N and 0 <= ny < M:
            _map[ny][nx].append(1)
            datas[i] = [nx, ny, S, T]
        else:
            # 出界 標記為死亡
            datas[i] = [-1, -1, -1, -1]

    # 魔王移開後 炸彈才放
    for C, R in bombPlaces:
        _map[C][R].append(2)

    for j in range(M):
        for i in range(N):
            if 1 in _map[j][i] and 2 in _map[j][i]:
                _map[j][i] = []
                
                for k in range(K):
                    if datas[k][0] == i and datas[k][1] == j:
                        datas[k] = [-1, -1, -1, -1]
count = 0
for j in range(M):
    for i in range(N):
        if 2 in _map[j][i]:
            count += 1
print(count)
