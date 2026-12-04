import sys
sys.setrecursionlimit(9999)

def dfs(idx, count):
    global resultsCount
    
    if count == K:
        resultsCount += 1
        if resultsCount == T:
            print(*(usedStudents))
            sys.exit()
        return
    
    if idx >= len(students):
        return
    
    studentNow = students[idx]
    # trying
    if studentNow['skill'] not in usedSkills and classCount[studentNow['class'] - 1] < 2:
        usedStudents.append(studentNow['id'])
        usedSkills.add(studentNow['skill'])
        classCount[studentNow['class'] - 1] += 1
        
        dfs(idx + 1, count + 1)

        usedStudents.pop()
        usedSkills.remove(studentNow['skill'])
        classCount[studentNow['class'] - 1] -= 1

    dfs(idx + 1, count)


### init ###
N, M, R, K, T = map(int, input().split())
skills = list(map(int, input().split()))

students = []
for i in range(M * R):
    students.append({
        'id': i + 1, 
        'class': (i // R) + 1, 
        'skill': skills[i]})

usedStudents = []    # 紀錄用過的學生編號 從1開始
usedSkills = set()    # 紀錄已儲存的技能
classCount = [0 for i in range(M)]    # 紀錄每班被記錄的人數 不能超過2
resultsCount = 0


### solving ###
dfs(0, 0)