idx = {
    '0101': 'A',
    '0111': 'B',
    '0010': 'C',
    '1101': 'D', 
    '1000': 'E', 
    '1100': 'F'}

ans = []

while True:
    try:
        N = int(input())
        inputed = [''.join(input().split()) for i in range(N)]
        string = ''
        for i in inputed:
            string += idx[i]
        ans.append(string)
    except EOFError:
        for i in ans:
            print(i)
        break