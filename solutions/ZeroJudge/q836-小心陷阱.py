K = int(input())
x1, y1 = map(int, input().split())
x2, y2 = map(int, input().split())

now = 0
hp = K

while hp > 0:
    now += hp
    if now % x1 == 0 :
        hp -= y1
    if now % x2 == 0 :
        hp -= y2
    
print(now)
