# APCS 實作練習 矩陣轉換
import copy

def new_B(w:int, h:int):
    temp = []
    for i in range(h):
        temp.append([0]*w)
    return temp
        
# 先寫橫的再寫直的
B = []

R, C, M = map(int, input().split(' '))
for i in range(R):
    temp = input().split(' ')
    B.append(temp)
dos = input().split(' ')
dos.reverse()

for i in range(M):
    tempB = copy.deepcopy(B)
    if dos[i] == '1': # 上下翻轉
        for j in range(R):
            for k in range(C):
                tempB[j][k] = B[R-1-j][k]
        B = copy.deepcopy(tempB)
    else: # 左右翻轉
        tempB = []
        for i in range(C):           # 原本的行數變成新矩陣的列數
            temp_row = []
            for j in range(R):
                temp_row.append(B[j][C-1-i])   # 旋轉90度逆時針
            tempB.append(temp_row)
        B = tempB
        R, C = C, R   # 交換矩陣的高寬


print(f"{R} {C}")
for row in B:
    print(' '.join(row))
  