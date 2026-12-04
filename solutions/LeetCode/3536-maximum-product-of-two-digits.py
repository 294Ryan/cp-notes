class Solution:
    def maxProduct(self, n: int) -> int:
        temp = list(map(int, str(n)))
        temp.sort()
        return temp[-1] * temp[-2]
