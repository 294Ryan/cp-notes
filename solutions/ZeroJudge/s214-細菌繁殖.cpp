#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int DIRES[4][2] = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int m, n, k;
    long long t;
    cin >> m >> n >> k >> t;
    vector<vector<int>> board(m, vector<int>(n));
    vector<int> numCounts(k + 1, 0);

    // 依照細菌編號收集初始位置
    vector<vector<int>> starts(k + 1);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> board[i][j];
            if (board[i][j] >= 1) {
                int id = board[i][j];
                numCounts[id]++;
                starts[id].push_back(i * n + j);
            }
        }
    }
    // Multi-source BFS
    queue<int> q;
    // 初始細菌依照編號由小到大進入 Queue
    for (int id = 1; id <= k; id++) {
        for (int pos : starts[id]) {
            q.push(pos);
        }
    }
    // BFS 最多擴散 T 分鐘
    long long minute = 0;
    while (!q.empty() && minute < t) {
        int sz = q.size();
        // 處理同一分鐘的所有細菌
        while (sz--) {
            int pos = q.front();
            q.pop();
            int y = pos / n;
            int x = pos % n;
            int id = board[y][x];

            for (int d = 0; d < 4; d++) {
                int ny = y + DIRES[d][0];
                int nx = x + DIRES[d][1];
                if (ny < 0 || ny >= m || nx < 0 || nx >= n) continue;
                if (board[ny][nx] == 0) {
                    board[ny][nx] = id;
                    numCounts[id]++;
                    q.push(ny * n + nx);
                }
            }
        }
        minute++;
    }

    for (int i = 1; i <= k; i++) {
        cout << numCounts[i];
        if (i != k) cout << " ";
    }
    cout << '\n';
    return 0;
}
