#include <iostream>
#include <vector>
using namespace std;

long long sum(vector<long long>& preSum, int l, int r){
    return preSum[r] - preSum[l - 1];
}

int main(){
    //// initialize ////
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> nums(n);
    vector<long long> preSum(n + 1, 0);
    for (int i = 0; i < n; i++){
        int temp;
        cin >> temp;
        nums[i] = temp;
        preSum[i + 1] = preSum[i] + temp;
    }

    vector<vector<int>> datas(m, vector<int>(4));
    for (int i = 0; i < m; i++){
        for (int j = 0; j < 4; j++){
            cin >> datas[i][j];
        }
    }

    //// main ////
    for (int i = 0; i < m; i++){
        int l = datas[i][0], r = datas[i][1], a = datas[i][2], b = datas[i][3];
        int k = -1;    // 答案
        double targe = double(a) / (a + b);
        double base = (double)sum(preSum, l, r);
        
        int left = l;
        int right = r;
        int mid;
        while (left <= right){
            mid = (left + right) / 2;
            bool cond1 = sum(preSum, l, mid - 1) / base < targe;
            bool cond2 = sum(preSum, l, mid) / base >= targe;
            if (cond1 && cond2){
                break;
            }else if  (!cond1){
                right = mid - 1;
            }else if (!cond2){
                left = mid + 1;
            }
        }
        k = mid;
        cout << k << "\n";
    }
    return 0;
}