# 拿到95分 後面沒拿到的應該是遞迴太深導致記憶體不足

def findRoot():
    for i in range(len(fatherRec)):
        if fatherRec[i] == None:
            return i + 1    # <-- 修正

def h(uIndex):  # <-- new
    global memory
    if memory[uIndex] != -1:
        return memory[uIndex]
    
    if tree[uIndex] == None:
        memory[uIndex] = 0
        return 0
    
    _list = []
    for vId in tree[uIndex]:
        _list.append(h(vId - 1))
    
    memory[uIndex] = max(_list) + 1
    return memory[uIndex]

import sys
sys.setrecursionlimit(99999)

N = int(input())
tree = [None] * N # 索引0代表編號1...以此類推
fatherRec = [None] * N
for i in range(1, N+1):
    inputed = list(map(int, input().split()))
    if inputed[0] != 0:
        tree[i - 1] = inputed[1:]
        for j in inputed[1:]:
            fatherRec[j - 1] = i

memory = [-1] * N   # <-- 新增以增加效能

record = [h(i) for i in range(N)]

print(rootId := findRoot())
h(rootId - 1)
print(sum(record))