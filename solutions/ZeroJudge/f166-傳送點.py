from collections import deque

N, P, L, R = map(int, input().split())
# 格子由左至右是0~(N-1)
# 若N=5則地圖如下
# 0  1  2  3  4
sData = list(map(int, input().split()))

nowPos = 0
queue = deque() # 結構: (位置, 當前步數)
visited = set()
reach = False

queue.append((0, 0))
visited.add(0)

if P == 0:
    reach = True
    ans = 0
    print(ans)
    exit()

# bfs
while (not reach) and queue:
    nowPos, step = queue.popleft()
    awaitCheck = (nowPos - L, nowPos + R)
    for item in awaitCheck:
        if 0 <= item < N:
            sTo = sData[item]
            if 0 <= sTo < N and not(sTo in visited):
                if sTo == P:
                    ans = step + 1
                    print(ans)
                    exit()

                queue.append((sTo, step + 1))
                visited.add(sTo)

print(-1)