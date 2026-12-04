#include <iostream>
using namespace std;

int binSearch(int goal, int* arr,int start, int len){
    int left = start;
    int right = len - 1;
    int mid;
    int ans = right;
    while (left <= right){
        mid = (left + right) / 2;
        if (arr[mid] >= goal){
            ans = mid;
            right = mid - 1;
        }else{
            left = mid + 1;
        }
    }
    return ans; // 最終答案
}

int main(){
    //// initialize ////
    int N, M;
    cin >> N >> M;
    // rooms: 0 ~ N-1
    
    int* pointSums = new int[N * 2]; // 前綴和
    cin >> pointSums[0];
    for (int i = 1; i < N; i++){
        int p;
        cin >> p;
        pointSums[i] = pointSums[i - 1] + p;
    }
    for (int i = 0; i < N; i++){
        pointSums[N + i] = pointSums[N - 1] + pointSums[i];
    }
    
    int* needs = new int[M];
    for (int i = 0; i < M; i++){
        cin >> needs[i];
    }
    int nowRoom = 0;
    //// main ////
    for (int i = 0; i < M; i++){
        int collected = 0;
        int need = needs[i];
        need = need % pointSums[N - 1];
        // 利用二分搜找出可滿足的最小解
        nowRoom = (binSearch(pointSums[nowRoom-1] + need, pointSums, nowRoom, N*2));
        nowRoom = (nowRoom + 1) % N;
    }
    
    cout << nowRoom << endl;
    delete[] pointSums;    
    delete[] needs;
    return 0;
}