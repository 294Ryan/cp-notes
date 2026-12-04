# 用雙重bfs解
from collections import deque

def bfs(start = None):
    global queue, visited, maxNum, nowNum
    if start != None:   # init
        maxNum = 0
        queue = deque() # 結構: tuple() : (nodeId, distanceFromStart)
        visited = set()
        queue.append((start, 0) )
        visited.add(start)
    
    while queue:
        nowId, nowNum = queue.popleft()
        # nowNum += 1
        if nowNum > maxNum:
            maxNum = nowNum
            farthestId = nowId  # new added
        
        neighbors = graph[nowId]

        for n in neighbors:
            if n not in visited:
                queue.append((n, nowNum + 1))
                visited.add(n)

    return farthestId, maxNum   # return the id of the farthest node and its distance from start


N = int(input())
graph : list = [[] for _ in range(N)]

for i in range(N-1):
    father, child = map(int, input().split())
    graph[father].append(child)
    graph[child].append(father) # new added

farthestNode1, distance1 = bfs(0)
farthestNode2, distance2 = bfs(farthestNode1)

print(distance2)