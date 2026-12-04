N = int(input())

lines = []
for i in range(N):
    L, R = map(int, input().split())
    lines.append([L, R])

# 1 先把線段依起點排序
lines.sort()

# 2 合併重疊區間
merged = []
start, end = lines[0]

for L, R in lines[1:]:
    if L <= end:  # 如果有重疊或相連
        end = max(end, R)  # 擴大右邊界
    else:
        merged.append([start, end])
        start, end = L, R

merged.append([start, end])

# 3 計算總長度
total = 0
for s, e in merged:
    total += (e - s)

print(total)