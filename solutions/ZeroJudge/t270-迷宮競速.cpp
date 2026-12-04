#include <bits/stdc++.h>
using namespace std;

int DIRES[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int r, c, e, t;
    cin >> r >> c >> e >> t;
    vector<vector<char>> maze(r, vector<char>(c));
    int sy, sx;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            char temp;
            cin >> temp;
            maze[i][j] = temp;
            if (temp == 'S'){
                sy = i;
                sx = j;
            }
        }
    }
    // 4D state arr: ( y -> x -> e_now -> t_left )
    vector<vector<vector<vector<bool>>>> visited(  
        r, vector<vector<vector<bool>>>(
            c, vector<vector<bool>>(
                e+1, vector<bool>(t+1, false)
            )
        )
    );
    visited[sy][sx][e][t] = true;

    int minStep = INT_MAX;
    queue<vector<int>> que;  // {y, x, e_now, t_left, step}
    que.push({sy, sx, e, t, 0});
    while (!que.empty()){
        int y = que.front()[0];
        int x = que.front()[1];
        int eNow = que.front()[2];
        int tLeft = que.front()[3];
        int step = que.front()[4];
        que.pop();

        if (maze[y][x] == 'D'){
            minStep = min(minStep, step);
            continue;
        }
        if (maze[y][x] == 'E' && tLeft > 0){
            eNow = e;
            tLeft--;
        }
        
        if (eNow <= 0) continue;

        eNow--;
        step++;
        for (auto&[dy, dx]: DIRES){
            int ny = y + dy;
            int nx = x + dx;
            if (!(0 <= ny && ny < r && 0 <= nx && nx < c)) continue;
            if (visited[ny][nx][eNow][tLeft] || maze[ny][nx] == 'X') continue;
            visited[ny][nx][eNow][tLeft] = true;
            que.push({ny, nx, eNow, tLeft, step});
        }
    }
    if (minStep == INT_MAX) cout << -1 << '\n';
    else cout << minStep << '\n';
    return 0;
}