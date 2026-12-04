class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        if len(s) == 0: return 0
        if len(s) == 1: return 1
        
        ch_map = dict()
        max_len = 0
        left = 0
        for right in range(len(s)):
            ch = s[right]
            if ch in ch_map and ch_map[ch] >= left:
                len_now = right - left
                max_len = max(max_len, len_now)
                left = ch_map[ch] + 1
            ch_map[ch] = right
        len_now = right - left + 1
        max_len = max(max_len, len_now)
        
        return max_len