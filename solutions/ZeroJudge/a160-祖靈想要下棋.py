import sys
sys.setrecursionlimit(99999)

def dfs(graph, y, x):
    global count, cantx
    
    for py in range(y):    # 檢查前面每一行
        # 找出之前該行的Q在哪裡
        for col in range(N):
            if graph[py][col] == 1:
                prevX = col
                break
        if abs(prevX - x) == abs(py - y) or prevX == x:
            # 檢查是否被攻擊到
            return False
    
    graph[y][x] = 1
    
    if y+1 >= N:    # 到底了 這個組合可以
        printGraph(graph)
        count += 1
        graph[y][x] = 0    # 回溯
        return True
    
    for nx in range(N):
        if not nx in cantx:
            cantx.append(nx)
            condition = dfs(graph, y+1, nx)
            cantx.pop()
    graph[y][x] = 0    # 回溯

def sovle(n):
    global count, cantx
    count = 0
    cantx = []
    graph = [[0 for i in range(n)] for j in range(n)]
    for nx in range(n):
        cantx.append(nx)
        dfs(graph, 0, nx)
        cantx.pop()
    return count

def printGraph(graph):
    for i in graph:
        for j in i:
            print('Q' if j == 1 else 'x', end = '')
        print()
    print()
        
while True:
    try:
        N = int(input())
        if N == 0: break
        ansCount = sovle(N)
        print(ansCount)
        print()
        
    except EOFError:
        break