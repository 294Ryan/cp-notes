#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int k;
    cin >> k;
    long long a, b;
    int ballot;
    long long aGot = 0;
    long long bGot = 0;
    for (int i = 0; i < k; i++){
        cin >> a >> b >> ballot;
        if (a > b) aGot += ballot;
        else bGot += ballot;
    }
    if (aGot > bGot) cout << "1 " << aGot << "\n";
    else cout << "2 " << bGot << "\n";
    
    return 0;
}
