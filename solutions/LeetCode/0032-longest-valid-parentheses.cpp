class Solution {
public:
    int longestValidParentheses(string s) {
        int count = 0;
        int stack = 0;
        for (char& ch: s){
            if (s == '('){
                stack++;
            }else{
                if (stack > 0){
                    stack--;
                    count++;
                }
            }

        }
    }
};
