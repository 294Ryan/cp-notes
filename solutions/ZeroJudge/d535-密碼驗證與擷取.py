NOT_PWD = "INCORRECT"
NO_EVEN = "0"

def judge(string):
    # 檢查規則一
    if not 10 <= len(string) <= 30:
        return NOT_PWD
    for char in string:
        if not(int(char) in [i for i in range(1, 10)]):
            return NOT_PWD
    
    # 檢查規則二
    if len(string) % 2:
        mid = len(string) // 2
        left = string[:mid]
        right = string[mid + 1:]
    else:
        midr = len(string) // 2 
        left = string[:midr]
        right = string[midr:]
    if not left == right[::-1]:
            return NOT_PWD
    
    # 檢查規則三
    lastC = int(string[0])
    for i in range(1, len(string)):
        nowC = int(string[i])
        if not nowC <= lastC * 2:
            return NOT_PWD
        lastC = nowC
    
    # 解密
    decrypted = ""
    for char in string:
        if int(char) % 2 == 0:
            decrypted += char
    if decrypted:
        return decrypted
    else:
        return NO_EVEN

_input = input()
print(judge(_input))
