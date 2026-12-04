K = int(input())
string = input()

# 建立連續編號序列
temp = [int(i.isupper()) for i in string]
count = [0,]    # 0, 1, 0, 1, ...
for i in temp:
    if i == 0:
        if len(count) % 2 == 1:
            count[-1] += 1
        else:
            count.append(1)
    else:
        if len(count) % 2 == 0:
            count[-1] += 1
        else:
            count.append(1)
            
# solving
maxLen = -float('inf')
now = 0
current_streak = 0

for c in count:
    if c == K:    # 長度等於K
        current_streak += 1
        
    elif c > K:    
        # 長度大於 K 可當字串的開頭或結尾
        # 目前長度 +1 後結算 然後重置為 1 (它自己是下一個的開頭)
        current_streak += 1
        maxLen = max(maxLen, current_streak)
        current_streak = 1
        
    else:    # 長度小於 K 不合法 交錯斷掉
        maxLen = max(maxLen, current_streak)
        current_streak = 0


maxLen = max(maxLen, current_streak)
 print(maxLen * K)