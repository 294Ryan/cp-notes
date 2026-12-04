#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> heights(n);
    for (int i = 0; i < n; i++) cin >> heights[i];

    long long _max = 0;
    for (int i = 0; i < n; i++){
        int heightLimit = heights[i];
        long long count = heightLimit;
        for (int j = i-1; j >= 0; j--){
            if (heights[j] >= heightLimit){
                count += heightLimit;
            }else{
                break;
            }
        }        
        for (int j = i+1; j < n; j++){
            if (heights[j] >= heightLimit){
                count += heightLimit;
            }else{
                break;
            }
        }
        if (count > _max) _max = count;
    }
    cout << _max;
    return 0;
}
