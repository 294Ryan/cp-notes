from collections import deque

X, Y = map(int, input().split())
N = int(input())

# 依序讀入所有點: 起點, 檢查點, 終點
all_points = []
for _ in range(N):
    all_points.append(tuple(map(int, input().split())))

_map = [list(map(int, input().split())) for _ in range(Y)]

DIRECTIONS = ((-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1))

total_steps = 0

# 將任務拆解: 從 point[i] 走到 point[i+1]
for i in range(N - 1):
    start_pt = all_points[i]
    end_pt = all_points[i+1]
    
    queue = deque([(start_pt[0], start_pt[1], 0)])    # (x, y, 當前段落步數)
    visited = [[False] * X for _ in range(Y)]    # 每一段任務重置visited
    visited[start_pt[1]][start_pt[0]] = True
    
    found_segment = False
    while queue:
        x, y, step = queue.popleft()
        
        if (x, y) == end_pt:
            total_steps += step
            found_segment = True
            break
            
        for dx, dy in DIRECTIONS:
            nx, ny = x + dx, y + dy
            if 0 <= nx < X and 0 <= ny < Y:
                # 只要是0 (路) 且沒走過就可以走
                if _map[ny][nx] == 0 and not visited[ny][nx]:
                    visited[ny][nx] = True
                    queue.append((nx, ny, step + 1))
    
print(total_steps)