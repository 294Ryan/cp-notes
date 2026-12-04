#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

int main(){
    char str[100+1]; // 最多存100個字元 多開一個放'\0'
    cin >> str;
    int len = strlen(str);

    int K;
    cin >> K;

    int* dos = new int[K];
    for (int i = 0; i < K; i++){
        cin >> dos[i];
    }

    //// main ////
    for (int i = 0; i < K; i++){
        int operate = dos[i];
        if (operate == 0){
            for (int j = 0; j < len; j += 2){
                swap(str[j], str[j+1]);
            }
        }else if(operate == 1){
            for (int j = 0; j < len; j += 2){
                char temp1 = str[j];
                char temp2 = str[j+1];
                if (temp1 <= temp2){
                    str[j] = temp1;
                    str[j+1] = temp2;
                }else{
                    str[j] = temp2;
                    str[j+1] = temp1;
                }
            }
        }else{
            char* left = new char[len/2];
            char* right = new char[len/2];
            for (int i = 0; i < len; i++){
                if (i < len/2){
                    left[i] = str[i];
                }else{
                    right[i - len/2] = str[i];
                }
            }
            char* temp = new char[len + 1]; // 多開一個長度放'\0'
            int ptr = 0;
            for (int i = 0; i < len/2; i++){
                temp[ptr] = left[i];
                temp[ptr+1] = right[i];
                ptr += 2;
            }
            temp[len] = '\0'; // 加上結束字元
            for (int i = 0; i < len; i++){
                str[i] = temp[i];
            }
            delete[] left;
            delete[] right;
            delete[] temp;
        }
    }

    cout << str;

    delete[] dos;
    return 0;
}
