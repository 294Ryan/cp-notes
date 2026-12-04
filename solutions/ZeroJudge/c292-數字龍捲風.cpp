#include <iostream>
using namespace std;
// 結構: {Y, X}
int DIRECTIONS[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}}; 

int main(){
    //// init ////
    int N;
    cin >> N;
    
    int dire; // direction
    cin >> dire; // 0左 -> 1上 -> 2右 -> 3下
    
    // 建立空map
    int** map = new int* [N];
    for (int i = 0; i < N; i++){
        map[i] = new int[N];
    }

    for (int i = 0; i < N; i++){
        for (int j = 0; j < N; j++){
            cin >> map[i][j];
        }
    }
    
    int nowX = N / 2;
    int nowY = N / 2;
    // dire = definded above

    int now = -1; // 現在所在位置的Num
    int step = 0; // 轉彎後累計走了幾步
    int turnTimes = 0; // 記錄這一輪轉了幾次
    int needTurn = 1; // 每走幾步要轉彎
                      // 每走2輪之後都要再多走一步
    //// main ////
    
    for (int i = 0; i < N*N; i++){
        now = map[nowY][nowX];
        cout << now;
        
        if (i == N * N - 1){
            break;
        }

        nowY += DIRECTIONS[dire][0];
        nowX += DIRECTIONS[dire][1];

        step += 1;
        
        if (step == needTurn){
            // 轉彎
            step = 0; // 重置這條線的計數
            dire = (dire + 1) % 4;
            turnTimes += 1;

            if (turnTimes == 2){
                // 加一步
                needTurn += 1;
                turnTimes = 0;
            }
        }
    }
    
    //// output ////
    cout << endl;
    
    //// release ////
    for (int i = 0; i < N; i++){
        delete[] map[i];
    }
    delete[] map;

    return 0;
}