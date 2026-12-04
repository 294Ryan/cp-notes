#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main(){
    int N, K;
    while(cin >> N >> K)
    {
    if (K > N) K = N;
    int* nums = new int[N];
    for (int i = 0; i < N; i++){
        cin >> nums[i];
    }
    vector<int> mins;
    vector<int> maxs;
    // 內容放num的index
    deque<int> windowMin;
    deque<int> windowMax;
    for (int i = 0; i < N; i++){
        // 先處理windowMin（遞增）
        if (!windowMin.empty() && windowMin.front() <= i - K){
            windowMin.pop_front(); // 舊的最小過期了
        }
        while (!windowMin.empty() && nums[i] < nums[windowMin.back()]){
            windowMin.pop_back(); // 把比新數字大的數字都踢掉
        }
        windowMin.push_back(i); // 現在可以加入新數字了
        
        // 再處理windowMax（遞減）
        if (!windowMax.empty() && windowMax.front() <= i - K){
            windowMax.pop_front();
        }
        while (!windowMax.empty() && nums[i] > nums[windowMax.back()]){
            windowMax.pop_back(); // 把比新數字小的數字都踢掉
        }
        windowMax.push_back(i); // 現在可以加入新數字了
        
        if (i >= K - 1){
            mins.push_back(nums[windowMin.front()]);
            maxs.push_back(nums[windowMax.front()]);
        }
    }
    
    cout << mins[0];
    for (int i = 1; i < N - K + 1; i++){
        cout << ' ' << mins[i];
    }
    
    cout << endl;
    
    cout << maxs[0];
    for (int i = 1; i < N - K + 1; i++){
        cout << ' ' << maxs[i];
    }
    
    cout << endl;
    
    delete[] nums;
    }
    return 0;
}