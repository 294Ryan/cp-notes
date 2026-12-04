#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<long long> presums(n+1);
    presums[0] = 0;
    for (int i = 1; i <= n; i++){
        long long temp;
        cin >> temp;
        presums[i] = presums[i-1] + temp;
    }
    int q;
    cin >> q;
    for (int i = 0; i < q; i++){
        int l, r;
        cin >> l >> r;
        cout << presums[r] - presums[l-1] << "\n";
    }
    return 0;
}
