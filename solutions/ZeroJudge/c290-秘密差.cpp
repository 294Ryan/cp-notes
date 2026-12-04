#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

int main(){
    int a = 0, b = 0;
    int  length;
    string numStr;

    cin >> numStr;
    length = numStr.length();
    for(int i = 0; i < length; i += 2){
        a += numStr.at(i) - '0';
    }

    for(int i = 1; i < length; i += 2){
        b += numStr.at(i) - '0';
    }

    cout << abs(a - b);
    return 0;
}