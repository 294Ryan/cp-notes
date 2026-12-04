R, C, M = map(int, input().split())
array = [list(map(int, input().split())) for i in range(R)]
dos = list(map(int, input().split()))
dos.reverse()

for do in dos:
    if do == 1:
        array.reverse()
    else:
        array = [list(row) for row in zip(*array)][::-1]
print(len(array), len(array[0]))
[print(' '.join(list(map(str, i)))) for i in array]