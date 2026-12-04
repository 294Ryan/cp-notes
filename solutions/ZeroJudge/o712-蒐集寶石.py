def change_way():
    global way
    if way == 4:
        way = 1
    else :
        way += 1

def temp_find():
    global way
    if way == 1:
        next_x = x
        next_y = y + 1
    elif way == 2:
        next_x = x + 1
        next_y = y
    elif way == 3:
        next_x = x
        next_y = y - 1
    else:
        next_x = x - 1
        next_y = y

    return next_x, next_y

'''
def find_next():
    global temp_next_x, temp_next_y, way

    temp_next_x, temp_next_y = temp_find()
    if temp_next_x >= M or temp_next_y >= N or temp_next_x < 0 or temp_next_y < 0 or map_[temp_next_x][temp_next_y] == -1:
        change_way()
        return find_next()
    else:
        return temp_next_x, temp_next_y
'''
def find_next():
    global way
    for _ in range(4):  # 最多轉四次
        temp_next_x, temp_next_y = temp_find()
        # 檢查是否出界或牆壁
        if (0 <= temp_next_x < M and 0 <= temp_next_y < N and map_[temp_next_x][temp_next_y] != -1):
            return temp_next_x, temp_next_y
        else:
            change_way()  # 右轉
    return x, y  # 理論上不會到這裡


M, N, K, r, c = map(int, input().split())
map_ = []
for i in range(M):
    map_.append(list(map(int, input().split())))

score = 0
way = 1 # 4 N ; 1 E ; 2 S ; 3 W
x = r
y = c
gems = 0

while True:
    if map_[x][y] == 0:
        break

    #score += 1
    score += map_[x][y]
    map_[x][y] -= 1
    gems += 1
    
    if score % K == 0:
        change_way()

    temp_next_x = int()
    temp_next_y = int()

    next_x, next_y = find_next()

    x = next_x
    y = next_y

print(gems)
