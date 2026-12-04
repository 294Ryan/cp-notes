from collections import deque

s = input()
stack = deque()     # 紀錄'('出現的index

'''
概念: 先找到'('到')'的範圍 (用stack依序從最內側的f()解開)
分割',' 再分割'*' 依序計算值 然後f(...)
全f()解開後再 分割',' 再分割'*' 依序算其值 乘起來就是最終答案!
'''

ptr = -1
while s.count('f') > 0:
    ptr += 1

    if s[ptr] == '(':
        stack.append(ptr)   # 押入'('的index
    elif s[ptr] == ')':
        startIndex = stack.pop()    # '('的位置
        endIndex = ptr     # ')'的位置
        nowSolving = s[startIndex + 1 : endIndex]
        splitedComma = nowSolving.split(',')

        for i in range(len(splitedComma)):
            splitedMultiply = splitedComma[i].split('*')
            splitedMultiply = list(map(eval, splitedMultiply))
            ansMultiply = 1
            
            for j in splitedMultiply:
                ansMultiply *= j

            splitedComma[i] = ansMultiply
            
        ansF = max(splitedComma) - min(splitedComma)
        lenAnsF = len(str(ansF))
        s = s[:startIndex - 1] + str(ansF) + s[endIndex + 1:]
        ptr = startIndex - 2 + lenAnsF

splitedMultiply = s.split('*')
splitedMultiply = list(map(eval, splitedMultiply))

ansFinal = 1
for i in splitedMultiply:
    ansFinal *= i
    
print(ansFinal)