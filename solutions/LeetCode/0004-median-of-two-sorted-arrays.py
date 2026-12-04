class Solution:
    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
        nums = nums1 + nums2
        nums.sort()
        k = len(nums)
        if k % 2:
            mid = k // 2
            return float(nums[mid])
        else:
            mid = k // 2
            return (nums[mid-1] + nums[mid]) / 2