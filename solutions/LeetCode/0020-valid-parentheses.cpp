#include <iostream>
#include <stack>
#include <string>
using namespace std;
class Solution {
public:
    bool isValid(string s) {
        if (s.length() == 1) return false;
        stack<char> _stack;
        bool isValid = true;
        for (char& ch: s){
            if (ch == '(' || ch == '[' || ch == '{'){
                _stack.push(ch);
            }else{
                if (_stack.empty()){
                    isValid = false;
                    break;
                }
                if (ch == ')'){
                    if (!(_stack.top() == '(')){
                        isValid = false;
                        break;
                    }
                }else if (ch == ']'){
                    if (!(_stack.top() == '[')){
                        isValid = false;
                        break;
                    }
                }else if (ch == '}'){
                    if (!(_stack.top() == '{')){
                        isValid = false;
                        break;
                    }
                }
                _stack.pop();
            }
        }
        if (!_stack.empty() && isValid) isValid = false;
        return isValid;
    }
};
