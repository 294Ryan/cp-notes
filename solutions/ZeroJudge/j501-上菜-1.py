# queue解
from collections import deque

ans = []

while True:
    try:
        N = int(input())
        cooked = []
        queue = dict()    # key: 餐點名稱, value: 各個訂單編號
        for i in range(N):
            temp1, temp2 = input().split()
            cooked.append(temp1)
            
            # 把誰點了什麼寫入queue
            if temp2 in queue:
                queue[temp2].append(i + 1)
            else:
                queue[temp2] = deque()
                queue[temp2].append(i + 1)
        
        # 讀完資料 開始計算
        ansNow = []
        for item in cooked:
            ansNow.append(str(queue[item].popleft()))
        ans.append(ansNow)
    except EOFError:
        for i in ans:
            print(' '.join(i))
        break