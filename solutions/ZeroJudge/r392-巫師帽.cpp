#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    unordered_map<int, int> count;
    for (int i = 0; i < n; ++i) {
        int temp;
        cin >> temp;
        count[temp]++;
    }

    long long total = 0;
    for (auto&[k, v]: count) {
        long long c = k + 1;  // 該顏色群組的總人數
        long long groups = (v + c - 1) / c;  // 計算需要多少個這樣的群組 (向上取整)
        total += groups * c;
    }
    cout << total << "\n";
    return 0;
}
