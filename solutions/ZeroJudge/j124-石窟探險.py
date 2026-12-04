class TreeNode:
    def __init__(self, value):
        self.value = value
        self.children = []


def buildTree():
    global now
    if record[now] == 0:
        return

    me = TreeNode(record[now])

    if record[now] % 2 == 1: # 3 children
        for i in range(3):
            now += 1
            me.children.append(buildTree())
    else: # 2 children
        for i in range(2):
            now += 1
            me.children.append(buildTree())

    return me


def dfs(node, parent):
    global total
    if node == None:
        return
    if parent != None:
        total += abs(node.value - parent.value)
    for i in node.children:
        dfs(i, node)

record = list(map(int, input().split()))

now = 0
root = buildTree()

total = 0
dfs(root, None)
print(total)
