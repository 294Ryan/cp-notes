#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

int DIRES[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

void show(vector<vector<int>>& graph, int h, int w){
    for (int i = 0; i < h; i++){
        for (int j = 0; j < w; j++){
            cout << graph[i][j];
            if (j < w-1) cout << " ";
        }
        cout << "\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int h, w, si, sj, z;
    cin >> h >> w >> si >> sj >> z; // si for y; sj for x
    vector<vector<int>> graph(h, vector<int>(w));
    for (int i = 0; i < h; i++){
        for (int j = 0; j < w ; j++){
            cin >> graph[i][j];
        }
    }
    
    int value = graph[si-1][sj-1];
    
    if (value == z){
        show(graph, h, w);
        return 0;
    }
    
    graph[si-1][sj-1] = z;
    queue<pair<int, int>> _que;
    _que.emplace(si-1, sj-1);
    while (!_que.empty()){
        auto [y, x] = _que.front();
        _que.pop();
        for (int i = 0; i < 4; i++){
            int dy = DIRES[i][0];
            int dx = DIRES[i][1];
            int ny = y + dy;
            int nx = x + dx;
            if (0 <= ny && ny < h && 0 <= nx && nx < w){
                if (graph[ny][nx] == value){
                    graph[ny][nx] = z;
                    _que.emplace(ny, nx);
                }
            }
        }
    }
    show(graph, h, w);
    return 0;
}
