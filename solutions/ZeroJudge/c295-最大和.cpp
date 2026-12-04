#include <iostream>
using namespace std;

int main(){
    //// init ////
    int N, M;
    cin >> N >> M;
    
    int numbersGroup[N][M];
    for (int i = 0; i < N; i++){
        for (int j = 0; j < M; j++){
        cin >> numbersGroup[i][j];
        }
    }
    
    //// main ////
     
    int selected[N];
    for (int i = 0; i < N; i++){
        int temp = -1;
        for (int j = 0; j < M; j++){
            if (numbersGroup[i][j] > temp){
                temp = numbersGroup[i][j];
            }
        }
        selected[i] = temp;
    }
    
    int sum = 0;
    for (int i = 0; i < N; i++){
        sum += selected[i];
    }
    cout << sum << endl;
    
    int okNumbers[N];
    int okLen = 0;
    int now = -1;
    
    for (int i = 0; i < N; i++){
        if (sum % selected[i] == 0){
            now += 1;
            okNumbers[now] = selected[i];
            okLen += 1;
        }
    }
    
    if (okLen == 0){
        cout << "-1";
    }else{
        for (int i = 0; i < okLen; i++){
            if (i != 0){
                cout << " ";
            }
            cout << okNumbers[i];
        }
    }
    return 0;
}