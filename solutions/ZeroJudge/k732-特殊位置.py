def find_es(d, d1, d2):
    sum_ = 0
    pos = None
    for i in range(N):
        for j in range(M):
            if abs(i-d1)+abs(j-d2) <= d:
                sum_ += A[i][j]

    if sum_ % 10 == A[d1][d2]:
        pos = [d1, d2]
    return pos

N, M = map(int, input().split())
A = []
for i in range(N):
    A.append(list(map(int, input().split())))

num = 0
record = []

for i in range(N):
    for j in range(M):
        temp = find_es(A[i][j], i, j)
        if temp == None:
            pass
        else:
            record.append(temp)

record.sort()

print(len(record))
for i, j in record:
    print(i, j)
