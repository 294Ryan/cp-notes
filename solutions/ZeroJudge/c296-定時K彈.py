N, M, K = map(int, input().split())
ans = 0
for i in range(N-K+1, N+1):
    ans = (ans + M) % i
print(ans +1)