# 95分 我覺得是測資太刁鑽(MemoryError) :D

from collections import deque

N = int(input())
startY, startX = map(int, input().split())    # 先讀縱坐標y 再讀橫坐標x
_map = [list(map(int, input().split())) for i in range(N)]

DIRECTIONS = [(-1, 0), (1, 0), (0, -1), (0, 1)]    # 上 下 左 右

count = 0
queue = deque()
visited = [[False for i in range(N)] for j in range(N)]

count += 1
queue.append((startY, startX))
visited[startY][startX] = True

while queue:
    y, x = queue.popleft()
    for dy, dx in DIRECTIONS:
        ny, nx = y + dy, x + dx
        if 0 <= ny < N and 0 <= nx < N and not(visited[ny][nx]):
            nowHeight = _map[y][x]
            nextHeight = _map[ny][nx]
            heightDiff = nextHeight - nowHeight
            if abs(heightDiff) <= 2:
                count += 1
                queue.append((ny, nx))
                visited[ny][nx] = True

print(count)