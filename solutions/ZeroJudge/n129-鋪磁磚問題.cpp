#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<long long> nums = {0, 1, 2, 4, 7, 13};
    
    int n;
    cin >> n;
    
    if (n < 5){
        cout << nums[n] << '\n';
        return 0;
    }
    for (int i = 6; i <= n; i++){
        nums.push_back(nums[i-3] + nums[i-2] + nums[i-1]);
    }
    cout << nums[n] << '\n';
     
    return 0;
}
