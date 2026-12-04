#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
using namespace std;

int main(){
    int M, N;
    cin >> M >> N;
    vector<string> colors(N);
    for (int i = 0; i < N; i++){
        cin >> colors[i];
    }
    
    unordered_map<string, int> windowCount;
    int nowCount = 0;
    int total = 0;
        
    for (int i = 0; i < N; i++){
        // 右邊進場
        if (windowCount[colors[i]] == 0){ // 新顏色
            nowCount++;
        }
        windowCount[colors[i]]++;
        
        if (i >= M){ // 窗口太大 要把左邊移掉了
            windowCount[colors[i - M]]--;
            if (windowCount[colors[i - M]] == 0){
                // 這個顏色移掉之後變成0了
                // 要把目前窗口的顏色數量-1
                nowCount--;
            }
        }
        
        if (i >= M - 1){
            if (nowCount == M){
                total++;
            }
        }
    }
    cout << total;
    return 0;
}