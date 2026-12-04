#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    int _max = 0;
    int _min = 1001;
    for (int i = 0; i < n; i++){
        int temp;
        cin >> temp;
        if (temp > _max){
            _max = temp;
        }
        if (temp < _min){
            _min = temp;
        }
    }

    cout << _min << " ";
    cout << _max << " ";
    if ((_max - _min + 1) == n){
        cout << "yes" << "\n";
    }else{
        cout << "no" << "\n";
    }

    return 0;
}