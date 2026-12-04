'''M, N, K = map(int, input().split(' '))
now = []
for i in range(M):
    now.append(input())
dos = []
for i in range(K):
    dos.append(list(map(int, input().split(' '))))

for i in range(K):
    do = dos[i]
    for j in now:'''

M, N, K = map(int, input().split(' '))
now = []
for i in range(M):
    now.append(input())
dos = []
for i in range(K):
    dos.append(list(map(int, input().split(' '))))

total = 0  # 總分數

for i in range(K):
    do = dos[i]
    new_now = []
    
    # 每個輪盤轉動
    for j in range(M):
        s = do[j] % N
        if s != 0:
            now[j] = now[j][-s:] + now[j][:-s]
        # 若 s == 0 就不動
        new_now.append(now[j])
    
    now = new_now

    # 計算這回合分數
    score = 0
    for c in range(N):
        # 統計這個位置的字母出現次數
        letters = []
        for j in range(M):
            letters.append(now[j][c])
        
        # 手動統計最大出現次數
        max_count = 0
        for x in letters:
            cnt = 0
            for y in letters:
                if x == y:
                    cnt += 1
            if cnt > max_count:
                max_count = cnt
        
        score += max_count
    
    total += score

print(total)

        
