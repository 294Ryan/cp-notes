#include <string>
using namespace std;

class Solution {
    public:
    string convert(string s, int numRows) {
        string ans = "";
        int k = s.length();
        int n = numRows;
        if (n == 1) return s;
        for (int i = 0; i < n; i++){
            for (int j = i; j < k; j += 2*n-2){
                ans += s[j];
                if (0 < i && i < n - 1){
                 // int x =     2 * n - 2 * (j % (2 * n - 2)) - 2;
                    int x = j + 2 * n - 2 * (j % (2 * n - 2)) - 2;
                    if (x < k){
                        ans += s[x];
                    }
                }
            }
        }
    return ans;
    }
};