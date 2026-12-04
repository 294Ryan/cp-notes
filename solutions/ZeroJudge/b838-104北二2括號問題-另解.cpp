#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    
    string str;
    int count;
    int leftPare;
    bool isValid;
    for (int i = 0; i < n; i++){
        count = 0;
        leftPare = 0;
        isValid = true;
        cin >> str;
        for (char& ch: str){
            if (ch == '('){
                leftPare++;
            }else{
                if (leftPare > 0){
                    leftPare--;
                    count++;
                }else{
                    isValid = false;
                    break;
                }
            }
        }
        if (leftPare > 0) isValid = false;
        if (isValid)
            cout << count << '\n';
        else
            cout << 0 << '\n';    
    }
    return 0;
}
