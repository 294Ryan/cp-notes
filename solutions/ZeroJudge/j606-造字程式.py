K, Q, R = map(int, input().split())
oriStr = input()
P = [list(map(int, input().split())) for i in range(Q)]
P = [[i - 1 for i in j] for j in P]
newStrs = []
lastStr = oriStr
for i in range(Q):
    do = P[i]
    nowStr = [None for i in range(K)]
    for n1, n2 in enumerate(do):
        nowStr[n2] = lastStr[n1]
    nowStr = "".join(nowStr)
    newStrs.append(nowStr)
    lastStr = nowStr

for i in range(R):
    for j in range(Q):
        print(newStrs[j][i], end = "")
    print()