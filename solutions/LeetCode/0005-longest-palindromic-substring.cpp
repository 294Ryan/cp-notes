#include <string>
using namespace std;

class Solution {
    public:
    string longestPalindrome(string s) {        
        if (s.length() == 2 && s[0] == s[1]) return s;
        int maxLen = 0;
        string maxStr = "";

        for (int i = 0; i < s.length(); i++){
            {
                // 測試奇數中心
                int lenNow = 1;
                int start = i;
                int end = i;

                for (int j  = 1; j <= s.length(); j++){
                        start--;
                        end++;
                    if (!(0 <= start && start < s.length() && 0 <= end && end < s.length())) break;
                    if (s[start] == s[end]){
                        lenNow += 2;
                    }else break;
                }
                if (lenNow > maxLen){
                    maxLen = lenNow;
                    maxStr = s.substr(start+1, lenNow);
                } 
            }

            {
                // 測試偶數中心
                int lenNow = 0;
                int start = i + 1;
                int end = i + 1 - 1;

                for (int j  = 1; j < s.length(); j++){
                        start--;
                        end++;
                    if (!(0 <= start && start < s.length() && 0 <= end && end < s.length())) break;
                    if (s[start] == s[end]){
                        lenNow += 2;
                    }else break;
                }
                if (lenNow > maxLen){
                    maxLen = lenNow;
                    maxStr = s.substr(start+1, lenNow);
                } 
            }

        }
        if (maxLen == 0) return s.substr(0, 1);
        return maxStr;
    }
};
