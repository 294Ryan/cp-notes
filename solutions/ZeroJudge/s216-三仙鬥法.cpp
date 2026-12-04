#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int R;
    cin >> R;
    while (R--) {
        long long a, b, c;
        cin >> a >> b >> c;

        short pa = a % 2;
        short pb = b % 2;
        short pc = c % 2;

        if (pa == pb && pb == pc) {
            cout << "A B C" << "\n";
        } else if (pa != pb && pa != pc) {
            cout << "A" << "\n";          // A 是唯一不同奇偶者
        } else if (pb != pa && pb != pc) {
            cout << "B" << "\n";
        } else {
            cout << "C" << "\n";
        }
    }
    return 0;
}
