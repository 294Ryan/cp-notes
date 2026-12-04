f1 = lambda n : n >= 60
f2 = lambda n : n < 60

num = int(input())
grades = input().split(' ')
for i in range(len(grades)):
    grades[i] = int(grades[i])
# grades = map(int, grades)
# print(grades)

grades.sort()

temps = [str(i) for i in grades]
s = ' '.join(temps)
print(s)

# after_grades = [(x-60) for x in grades]

temp1 = list(filter(f1, grades)) # pass
temp2 = list(filter(f2, grades)) # defaued

if temp2:
    print(max(temp2))
else:
    print('best case')

if temp1:
    print(min(temp1))
else:
    print('worst case')
