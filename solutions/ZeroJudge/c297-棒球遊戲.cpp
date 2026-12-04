#include <iostream>
#include <string>
using namespace std;

int main() {
    //// initialize ////
    int times[9];
    string* datas[9];
    for (int i = 0; i < 9; i++) {
        cin >> times[i];
        datas[i] = new string[times[i]];
        for (int j = 0; j < times[i]; j++) {
            cin >> datas[i][j];
        }
    }
    int B;
    cin >> B;

    int score = 0;
    bool playCondition[3] = {false, false, false}; // 記錄每一個壘包是否有人上壘
    
    int now_batter = 0; // 目前第幾棒
    int player_round[9] = {0}; // 紀錄每個人各自打到第幾球
    int getOutTemp = 0;
    int getOutTotal = 0;

    //// main ////
    while (getOutTotal < B) {
        string operate = datas[now_batter][player_round[now_batter]];
        player_round[now_batter]++;

        if (operate == "FO" || operate == "GO" || operate == "SO") {
            getOutTemp++;
            getOutTotal++;
            if (getOutTemp == 3) {
                getOutTemp = 0;
                if (getOutTotal == B) break;
                // 三出局清空壘包
                playCondition[0] = playCondition[1] = playCondition[2] = false;
            }
        } else {
            // 安打進壘
            if (operate == "1B") {
                if (playCondition[2]) score++;
                playCondition[2] = playCondition[1];
                playCondition[1] = playCondition[0];
                playCondition[0] = true;
            } else if (operate == "2B") {
                if (playCondition[2]) score++; // 三壘得分
                if (playCondition[1]) score++; // 二壘得分
                playCondition[2] = playCondition[0]; // 一壘跑者上三壘
                playCondition[1] = true; // 打者上二壘
                playCondition[0] = false; // 一壘變空
            } else if (operate == "3B") {
                if (playCondition[2]) score++;
                if (playCondition[1]) score++;
                if (playCondition[0]) score++;
                playCondition[2] = true; // 打者上三壘
                playCondition[1] = playCondition[0] = false;
            } else if (operate == "HR") {
                if (playCondition[2]) score++;
                if (playCondition[1]) score++;
                if (playCondition[0]) score++;
                score++; // 打者得分
                playCondition[0] = playCondition[1] = playCondition[2] = false;
            }
        }
        // 下一個棒次
        now_batter = (now_batter + 1) % 9;
    }

    //// output ////
    cout << score << endl;

    //// release ////
    for (int i = 0; i < 9; i++) {
        delete[] datas[i];
    }
    return 0; 
}