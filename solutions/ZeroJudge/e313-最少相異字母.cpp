#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(){
    int N;
    cin >> N;
    
    string* strs = new string[N];
    for (int i = 0; i < N; i++){
        cin >> strs[i];
    }
    sort(strs, strs + N);   // 排序之後才能比較字典序

    char letters[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 
    'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

    int count;
    string str;
    int minIndex = 0;
    int minValue = 27;
    for (int i = 0; i < N; i++){
        count = 0;
        str = strs[i];
        for (int j = 0; j < 26; j++){
            if (str.find(letters[j]) != string::npos){
                count++;
            }
        }
        if (count < minValue){
            minIndex = i;
            minValue = count;
        }
    }

    cout << strs[minIndex];

    return 0;
}