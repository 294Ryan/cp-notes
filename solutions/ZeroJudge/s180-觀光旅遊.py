def binSearchS(goal):
    left = 0
    right = M
    while left < right:
        mid = (left + right) // 2
        
        if starts[mid] <= goal:   # 含等於 當天開始也看得到
            left = mid + 1
        else:
            right = mid
    return left
    
def binSearchE(goal):
    left = 0
    right = M
    while left < right:
        mid = (left + right) // 2
        
        if ends[mid] < goal:   # 不含等於 當天結束也看得到
            left = mid + 1
        else:
            right = mid
    return left

N, M = map(int, input().split())
dates = list(map(int, input().split()))
perfData = [list(map(int, input().split())) for i in range(M)]

count = 0
memo = dict()   # (抵達日期, 對應答案)

starts = [i[0] for i in perfData]
starts.sort()
ends = [i[1] for i in perfData]
ends.sort()

for date in dates:
    if date in memo:
        count += memo[date]
        continue
        
    firstS = binSearchS(date)   # 開始的數量
    lastE = binSearchE(date)    # 結束的數量
    
    num = firstS - lastE
    count += num
    memo[date] = num
    
print(count)