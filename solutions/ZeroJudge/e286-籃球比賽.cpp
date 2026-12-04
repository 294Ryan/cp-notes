#include <iostream>
using namespace std;

int main(){
    int games[4][4];
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            cin >> games[i][j];
        }
    }
    int scores[4];
    for (int i = 0; i < 4; i++){
        int sum = 0;
        for (int j = 0; j < 4; j++){
            sum += games[i][j];
        }
        scores[i] = sum;
    }
    cout << scores[0] << ":" << scores[1] << endl;
    cout << scores[2] << ":" << scores[3] << endl;
    
    bool final1 = scores[0] > scores[1];
    bool final2 = scores[2] > scores[3];
    
    if (final1 == final2){
        if (final1){
            cout << "Win" << endl;
        }else{
            cout << "Lose" << endl;
        }
    }else{
        cout << "Tie" << endl;
    }
    
    return 0;
}