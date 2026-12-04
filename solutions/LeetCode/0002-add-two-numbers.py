# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
        
class Solution:    
    def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        num1 = ""
        now = l1
        while now.next is not None:
            num1 += str(now.val)
            now = now.next
        num1 += str(now.val)
        num1 = int("".join(reversed(num1)))
        
        num2 = ""
        now = l2
        while now.next is not None:
            num2 += str(now.val)
            now = now.next
        num2 += str(now.val)
        num2 = int("".join(reversed(num2)))

        added = num1 + num2
        added = list(map(int, list(reversed(str(added)))))
        length = len(added)
        if length == 1:
            result_node = ListNode(int(added[0]))
        else:
            result_node = ListNode(int(added[0]), self.next_node(added, 1, length))
        
        return result_node

    def next_node(self, added, n, length):
        if n == length - 1:
            return ListNode(added[n])
        else:
            return ListNode(added[n], self.next_node(added, n + 1, length))