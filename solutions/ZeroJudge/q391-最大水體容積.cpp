#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
using namespace std;

// 上 下 左 右
int DYs[4] = {-1, 1, 0, 0};
int DXs[4] = {0, 0, -1, 1};
int INF = 1e9;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int i, j;
    cin >> i >> j;
    vector<vector<int>> map(i, vector<int>(j));
    for (int a = 0; a < i; a++){
        for (int b = 0; b < j; b++){
            cin >> map[a][b];
        }
    }

    vector<vector<int>> waterLevel(i, vector<int>(j, INF));
    queue<pair<int, int>> que;
    
    for (int a = 0; a < i; a++){
        for (int b = 0; b < j; b++){
            if (a == 0 || a == i-1 || b == 0 || b == j-1){
                que.emplace(a, b);
                waterLevel[a][b] = map[a][b];
            }
        }
    }

    while (!que.empty()){
        auto[y, x] = que.front();
        que.pop();
        for (int a = 0; a < 4; a++){
            int ny = y + DYs[a];
            int nx = x + DXs[a];

            if (0 <= ny && ny < i && 0 <= nx && nx < j){
                int limitHeight = max(map[ny][nx], waterLevel[y][x]);
                if (waterLevel[ny][nx] > limitHeight){
                    waterLevel[ny][nx] = limitHeight;
                    que.emplace(ny, nx);
                }
            }
        }
    }

    long long count = 0;
    for (int a = 0; a < i; a++){
        for (int b = 0; b < j; b++){
            count += waterLevel[a][b] - map[a][b];
        }
    }

    cout << count << endl;
    return 0;
}