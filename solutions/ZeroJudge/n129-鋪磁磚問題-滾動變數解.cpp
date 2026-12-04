#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    
    if      (n == 1) {cout << 1 << '\n'; return 0;}
    else if (n == 2) {cout << 2 << '\n'; return 0;}
    else if (n == 3) {cout << 4 << '\n'; return 0;}
    
    long long a = 1;
    long long b = 2;
    long long c = 4;

    for (int i = 0; i < n - 3; i++){
        long long temp = a+b+c;
        a = b;
        b = c;
        c = temp;
    }
    cout << c << '\n';
     
    return 0;
}
