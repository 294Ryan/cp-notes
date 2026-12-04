
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

const int MOD = 1000000007;

struct Value {
    bool isCell;
    int row, col;
    int num;
};

pair<Value, Value> split(string s) {
    s = s.substr(1);

    int pos = s.find('+');
    string parts[2] = {
        s.substr(0, pos),
        s.substr(pos + 1)
    };

    Value v[2];

    for (int i = 0; i < 2; i++) {
        if (isdigit(parts[i][0])) {
            v[i].isCell = false;
            v[i].num = stoi(parts[i]);
        } else {
            v[i].isCell = true;
            v[i].col = parts[i][0] - 'A';
            v[i].row = stoi(parts[i].substr(1)) - 1;
        }
    }

    return {v[0], v[1]};
}

bool calc(int i, int j, vector<vector<string>>& sheet, vector<vector<int>>& result, vector<vector<int>>& state) {
    if (state[i][j] == 2) return result[i][j] != -1;  // 已經計算完成
    if (state[i][j] == 1) return false;  // 正在計算 為循環參照

    state[i][j] = 1;
    string now = sheet[i][j];

    if (isdigit(now[0])) {
        result[i][j] = stoi(now);
        state[i][j] = 2;
        return true;
    }

    auto [v1, v2] = split(now);
    long long a, b;
    if (v1.isCell) {
        if (!calc(v1.row, v1.col, sheet, result, state)) {
            result[i][j] = -1;
            state[i][j] = 2;
            return false;
        }
        a = result[v1.row][v1.col];
    } else {
        a = v1.num;
    }

    if (v2.isCell) {
        if (!calc(v2.row, v2.col, sheet, result, state)) {
            result[i][j] = -1;
            state[i][j] = 2;
            return false;
        }
        b = result[v2.row][v2.col];
    } else {
        b = v2.num;
    }

    result[i][j] = (a + b) % MOD;
    state[i][j] = 2;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int m, n;
    cin >> m >> n;

    vector<vector<string>> sheet(m, vector<string>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> sheet[i][j];
        }
    }

    vector<vector<int>> result(m, vector<int>(n, -1));
    vector<vector<int>> state(m, vector<int>(n, 0));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            calc(i, j, sheet, result, state);
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (result[i][j] == -1) cout << "ERROR";
            else cout << result[i][j];
            if (j < n-1) cout << ' ';
        }
        cout << '\n';
    }
}
