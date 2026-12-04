def check_A(poem):
    for i in poem:
        if i[1] == i[3]:
            return 'A'
        if i[1] != i[5]:
            return 'A'
    return ''
    
def check_B(poem):
    if poem[0][6] != '1':
        return "B"
    if poem[1][6] != '0':
        return "B"
    return ''
    
def check_C(poem):
    if poem[0][1] == poem[1][1]:
        return "C"
    if poem[0][3] == poem[1][3]:
        return "C"
    if poem[0][5] == poem[1][5]:
        return "C"
    return ''

def check(poem):
    error = ''
    error = error + check_A(poem)
    error = error + check_B(poem)
    error = error + check_C(poem)
    if error == '':
        return None
    else:
        return error
    
N = int(input())
poems = []
for i in range(N):
    poems.append([input().split() for i in range(2)])

for i in poems:
    print(check(i))