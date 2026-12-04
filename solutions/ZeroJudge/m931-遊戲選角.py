# APCS 實作練習 : 遊戲選角

afters = []
ans = []

n = int(input())
for i in range(n):
    a, b = input().split(" ")
    a = int(a)
    b = int(b)
    c = a ** 2 + b ** 2
    afters.append(c)
    ans.append(f'{a} {b}')

max1 = max(afters)
index = afters.index(max1)
afters.pop(index)
ans.pop(index)

max2 = max(afters)
index = afters.index(max2)
s = ans[index]
print(s)