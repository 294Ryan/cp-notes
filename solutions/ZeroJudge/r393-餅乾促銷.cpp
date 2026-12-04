#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, C;
    cin >> N >> C;
    vector<pair<int, int>> a(N);
    for (int i = 0; i < N; i++) cin >> a[i].first >> a[i].second;

    vector<int> dp(C + 1, INF);
    dp[0] = 0;
    for (int i = 0; i < N; i++) {
        int cost = a[i].first;
        int gain = a[i].first + a[i].second;

        for (int j = 0; j <= C; j++) {
            if (dp[j] == INF) continue;

            int nxt = min(C, j + gain);
            dp[nxt] = min(dp[nxt], dp[j] + cost);
        }
    }
    cout << dp[C] << '\n';
    return 0;
}
    
