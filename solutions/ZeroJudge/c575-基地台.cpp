#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    //// initialize ////
    int N, K;
    cin >> N >> K;
    
    int* posData = new int[N];
    for (int i = 0; i < N; i++){
        cin >> posData[i];
    }
    sort(posData, posData + N);
    int* newData = unique(posData, posData + N);
    int newSize = newData - posData; // 指標運算
    // 地圖： 0 ~ N-1
    // 站點： posData紀錄
    int okLeft, okRight;
    bool canCover = false;
    
    //// main ////
    int _left = 1;
    long long _right = 1000000000; // 設最大
    int mid; // 測試直徑
    int ans = _right;
    while (_left <= _right){
        mid = (_left + _right) / 2;
        // 貪婪檢查
        int count = 0;      // 用了幾個基地台
        int currentEnd = -1; // 目前基地台覆蓋到的最遠座標
        
        for (int i = 0; i < newSize; i++){
            if (posData[i] > currentEnd){
                count += 1;
                currentEnd = posData[i] + mid; // 放一個基地台 蓋到 pos+mid
            }
        }
        
        if (count <= K){   // K個基地台是否夠用
            ans = mid;      // 更新答案
            _right = mid - 1; // 試著找更小的直徑
        }else{
            _left = mid + 1;  // 不夠用 直徑要加大
        }
    }
    
    cout << ans << endl;
    
    //// release ////
    delete[] posData;
    return 0;
}