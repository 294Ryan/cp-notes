#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;

int main(){
    unsigned long long N;
    vector<unsigned long long> fibonacci;
    fibonacci.push_back(0);
    fibonacci.push_back(1);
    fibonacci.push_back(2);
    int maxStage = 2;
    while (cin >> N){
        if (N <= maxStage){
            cout << fibonacci[N] % MOD << endl;
        }else{
            for (int i = maxStage + 1; i <= N; i++){
                fibonacci.push_back((fibonacci[i - 2] + fibonacci[i - 1]) % MOD);
            }
            maxStage = N;
            cout << fibonacci[N] % MOD << endl;
        }
    }
    return 0;
}