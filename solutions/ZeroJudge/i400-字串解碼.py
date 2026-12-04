M, N = map(int, input().split())
works = []
for i in range(M):
    works.append(list(input()))
works.reverse()

s = input()

for work in works:
    t = ''
    for i in reversed(work):
        if i == '0':
            t = s[-1] + t
            s = s[:-1]
        else:
            t = t + s[-1]
            s = s[:-1]
    s = t

    count1 = work.count('1')

    if count1 % 2 == 0:
        pass
    else:
        
        if len(s) % 2 == 0:
            _mid = len(s) // 2
            left = s[:_mid]
            right = s[_mid:]

            s = right + left

        else:
            _mid = len(s) //2
            mid = s[_mid]
            left = s[:_mid]
            right = s[_mid+1:]

            s = right + mid + left

print(s)