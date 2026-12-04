#include <iostream>
using namespace std;

int* _data; // 全域指標變數

void go(int index){
    if (_data[index] == -1) return;
    int now = _data[index];
    _data[index] = -1;
    if (now != -1) {
        go(now);
    }
}

int main(){
    int N;
    cin >> N;
    
    _data = new int[N];
    for (int i = 0; i < N; i++){
        cin >> _data[i];
    }
    int count = 0;
    for (int i = 0; i < N; i++){
        if (_data[i] != -1){
            count++;
            go(i);
        }
    }
    cout << count;
    delete[] _data;
    return 0;
}
