#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 算長度 len 的內部能產生的組合數
long long countInner(int len) {
    if (len == 0) return 1;
    if (len == 1) return 3;
    long long cnt = (len % 2 == 1) ? 3 : 1;
    for (int i = 0; i < len / 2; i++) {
        cnt *= 5;
    }
    return cnt;
}

// 算長度 L 的總數量
long long countLength(int L) {
    if (L == 1) return 3;
    return 4 * countInner(L - 2);
}

void solve(long long N) {
    if (N == 1) { cout << 0 << "\n"; return; }
    if (N == 2) { cout << 1 << "\n"; return; }
    if (N == 3) { cout << 8 << "\n"; return; }

    N -= 3; // 扣除長度為 1 的前三個
    int L = 2;
    while (true) {
        long long cnt = countLength(L);
        if (N <= cnt) break;
        N -= cnt;
        L++;
    }

    long long idx = N - 1; // 轉為 0-indexed 排名
    string res(L, ' ');

    vector<pair<char, char>> outer_pairs = {{'1','1'}, {'6','9'}, {'8','8'}, {'9','6'}};
    vector<pair<char, char>> inner_pairs = {{'0','0'}, {'1','1'}, {'6','9'}, {'8','8'}, {'9','6'}};
    vector<char> mid_digits = {'0', '1', '8'};

    // 填入最外層
    long long inner_cnt = countInner(L - 2);
    int p = idx / inner_cnt;
    idx %= inner_cnt;
    res[0] = outer_pairs[p].first;
    res[L - 1] = outer_pairs[p].second;

    // 填入內層
    for (int i = 1; i < L / 2; i++) {
        long long rem_cnt = countInner(L - 2 - 2 * i);
        p = idx / rem_cnt;
        idx %= rem_cnt;
        res[i] = inner_pairs[p].first;
        res[L - 1 - i] = inner_pairs[p].second;
    }

    // 若長度為奇數，填入最中間
    if (L % 2 == 1) {
        res[L / 2] = mid_digits[idx];
    }

    cout << res << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long N;
    while (cin >> N && N != 0) {
        solve(N);
    }
    return 0;
}