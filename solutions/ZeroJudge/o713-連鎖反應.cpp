#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int M, N, Q;
int grid[505][505];
int dist_left[505][505];
bool visited[505][505];
bool radius_used[505][505];
int treasure_r, treasure_c;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

bool check(int R0) {
    // 1. 每次測試重新初始化狀態陣列
    for (int r = 0; r < M; ++r) {
        for (int c = 0; c < N; ++c) {
            dist_left[r][c] = -1;
            visited[r][c] = false;
            radius_used[r][c] = false;
        }
    }

    queue<pair<int, int>> q;

    // 2. 初始化寶藏位置
    visited[treasure_r][treasure_c] = true;
    dist_left[treasure_r][treasure_c] = R0;
    int triggered_count = 1;

    if (triggered_count >= Q) return true;

    q.push({treasure_r, treasure_c});

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        int rem = dist_left[r][c];

        // 3. 觸發連鎖反應：若踩到半徑 > 0 的陷阱且尚未發射過，可更新最大剩餘步數
        if (!radius_used[r][c] && grid[r][c] > 0) {
            rem = max(rem, grid[r][c]);
            radius_used[r][c] = true;
            dist_left[r][c] = rem;
        }

        if (rem <= 0) continue;

        // 4. 向四個方向擴散
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < M && nc >= 0 && nc < N && grid[nr][nc] != -1) {
                if (!visited[nr][nc]) {
                    visited[nr][nc] = true;
                    triggered_count++;
                    if (triggered_count >= Q) return true; // 剪枝提早返回
                }

                int new_rem = rem - 1;
                // 只有當能提供更遠的傳播步數時才入隊，確保效能
                if (new_rem > dist_left[nr][nc]) {
                    dist_left[nr][nc] = new_rem;
                    q.push({nr, nc});
                }
            }
        }
    }

    return triggered_count >= Q;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    if (!(cin >> M >> N >> Q)) return 0;

    for (int r = 0; r < M; ++r) {
        for (int c = 0; c < N; ++c) {
            cin >> grid[r][c];
            if (grid[r][c] == -2) {
                treasure_r = r;
                treasure_c = c;
            }
        }
    }

    // 二分搜尋：考慮障礙物繞路，上界應設為 M * N
    int L = 0, R = M * N, ans = R;

    while (L <= R) {
        int mid = L + (R - L) / 2;
        if (check(mid)) {
            ans = mid;
            R = mid - 1; // 尋找更小的可能半徑
        } else {
            L = mid + 1;
        }
    }

    cout << ans << "\n";
    return 0;
}

/*
#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

int DIRES[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

int main(){
    ios:: sync_with_stdio(false);
    cin.tie(0);
    int m, n, q;
    cin >> m >> n >> q;
    vector<vector<int>> _map(m, vector<int>(n));
    int startY, startX;
    for (int i = 0; i < m; i++){
        for (int j = 0; j < n; j++){
            int temp;
            cin >> temp;
            if (temp == -2){
                startY = i;
                startX = j;
            }
            _map[i][j] = temp;
        }
    }

    int left = 1;
    int right = 30;
    int lastOk = right;
    while (left <= right){
        queue<pair<int, int>> que;
        que.emplace(startY, startX);
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        visited[startY][startX] = true;
        int mid = (left + right) / 2;
        int _count = 1;
        int radius;
        while (!que.empty()){
            auto[y, x] = que.front();
            que.pop();
            radius = _map[y][x];
            if (radius == -2){
                radius = mid;
            }
            for (auto[dy, dx]: DIRES){
                for (int r = 1; r <= radius; r++){
                    int ny = y + dy * r;
                    int nx = x + dx * r;
                    if (!(0 <= ny && ny < m && 0<= nx && nx <n)){
                        break;
                    }
                    if (_map[ny][nx] == -1){
                        break;
                    }
                    _count++;
                    if (_map[ny][nx] > 0 && !visited[ny][nx]){
                        que.emplace(ny, nx);
                    }
                    if (!visited[ny][nx]){
                        visited[ny][nx] = true;
                    }
                }
            }
        }

        if (_count >= q){
            right = mid - 1;
            lastOk = mid;
        }else{
            left = mid + 1;
        }
    }
    cout << lastOk;
    return 0;
}*/