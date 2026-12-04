#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;

int bsS(int target, vector<int>& Ss){
    int left = 0;
    int right = m-1;
    int lastOk = 0;
    while (left <= right){
        int mid = (left + right) / 2;
        if (Ss[mid] <= target){
            if (mid+1 > lastOk) lastOk = mid+1;
            left = mid + 1;
        }else{
            right = mid - 1;
        } 
    }
    return lastOk;
}

int bsE(int target, vector<int>& Es){
    int left = 0;
    int right = m-1;
    int lastOk = 0;
    while (left <= right){
        int mid = (left + right) / 2;
        if (Es[mid] < target){
            if (mid+1 > lastOk) lastOk = mid+1;
            left = mid + 1;
        }else{
            right = mid - 1;
        } 
    }
    return lastOk;
}



int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    vector<int> Ts(n);
    for (int i = 0; i < n; i++) cin >> Ts[i];
    vector<int> Ss(m);
    vector<int> Es(m);
    for (int i = 0; i < m; i++){
        cin >> Ss[i];
        cin >> Es[i];
    }
    sort(Ss.begin(), Ss.end());
    sort(Es.begin(), Es.end());
    long long count = 0;
    for (int t: Ts){
        count += (bsS(t, Ss) - bsE(t, Es));
    }
    cout << count;
    return 0;
}
