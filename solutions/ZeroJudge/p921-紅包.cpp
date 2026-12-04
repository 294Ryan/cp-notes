#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    long long sum = 0;
    int a, b, c;
    for (int i = 0; i < n; i++){
        cin >> a >> b >> c;
        sum += a*100 + b*500 + c*1000;
    }
    cout << sum << "\n";
    return 0;
}
