#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const int MOD = 1000000007;

// 快速冪求 (base^exp) % MOD
long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

// 求模逆元
long long modInverse(long long n) {
    return power(n, MOD - 2);
}

// 預先計算 1! ~ 9! 的模逆元
long long invFact[10];

void precompute() {
    long long fact = 1;
    invFact[0] = 1;
    for (int i = 1; i <= 9; i++) {
        fact = (fact * i) % MOD;
        invFact[i] = modInverse(fact);
    }
}

// 計算 C(n, k) % MOD，其中 k <= 9 非常小
long long C_small_k(long long n, int k) {
    if (k < 0 || k > n) return 0;
    if (k == 0) return 1;
    
    long long num = 1;
    for (int i = 0; i < k; i++) {
        num = (num * ((n - i) % MOD)) % MOD;
    }
    return (num * invFact[k]) % MOD;
}

void solve() {
    string S;
    while (cin >> S) {
        int L = S.length();

        // 計算位數小於 L 的階梯數字個數：C(L + 8, 9) - 1
        long long ans = (C_small_k(L + 8, 9) - 1 + MOD) % MOD;

        // 計算位數等於 L 且 <= N 的階梯數字個數
        int prev = 1;
        bool is_valid_ladder = true;

        for (int i = 0; i < L; i++) {
            int d = S[i] - '0';
            int rem = L - 1 - i; // 剩餘位數

            // 當前位填 x，其中 x < d 且 x >= prev
            for (int x = prev; x < d; x++) {
                // 剩餘 rem 位填 >= x 的數字，方案數為 C(rem + 9 - x, 9 - x)
                ans = (ans + C_small_k(rem + 9 - x, 9 - x)) % MOD;
            }

            // 如果當前數字小於上一個數字，無法繼續維持階梯性質
            if (d < prev) {
                is_valid_ladder = false;
                break;
            }

            prev = d;
        }

        // 若 N 本身也是階梯數字，加上 N
        if (is_valid_ladder) {
            ans = (ans + 1) % MOD;
        }

        cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    precompute();
    solve();

    return 0;
}

/*****************
​長度 < L 的階梯數：由重複組合 H(9, k) = (k+8)/8 搭配曲棍球棒恆等式，求和化簡為一式算出：(L+8)/9 - 1。
​長度 = L 且 <= N 的階梯數：由高位至低位掃描（設當前位為 d、前位為 prev、剩餘 R 位）：
​當 d > prev：可填數字 x 屬於 [prev, d-1]。利用曲棍球棒公式將迴圈累加簡化為兩組合數相減：(R+10-prev)/(9-prev) - (R+10-d)/(9-d)，實現 O(1) 轉移。
​當 d < prev：說明 N 破壞非遞減規則，直接提早中斷。
​N 本身合法性：若順利掃描完畢，代表 N 本身亦為階梯數，答案 +1。
​效能優勢：預先利用費馬小定理求出階乘的模逆元，使單次組合數 C(n, k)（k  9）達到 O(1) 計算，全程式達 O(L) 時間與 O(L) 空間。
******************/
