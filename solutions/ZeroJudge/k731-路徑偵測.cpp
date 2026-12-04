#include<iostream>
using namespace std;

int main(){
    int N;
    cin >> N;
    
    int** datas = new int*[N];
    for (int i = 0; i < N; i++){
        datas[i] = new int[2];
    }
    
    for (int i = 0; i < N; i++){
        cin >> datas[i][0] >> datas[i][1];
    }
    int leftCount = 0; // 左轉計數
    int rightCount = 0; // 右轉計數
    int rotationCount = 0; // 迴轉計數
    
    int x = 0;
    int y = 0;
    int direction = 2; // 1上; 2右; 3下; 4左
    for (int  i = 0; i < N; i++){
        int nx = datas[i][0];
        int ny = datas[i][1];
        
        // 先算出現在新方向
        int nd = 0;
        if (x == nx && y == ny){
            // bug 不動
            return 1;
        }else if (x == nx){
            if (ny > y){
                nd = 1;
            }else{
                nd = 3;
            }
        }else if (y == ny){
            if (nx > x){
                nd = 2;
            }else{
                nd = 4;
            }
        }else{
            // bug 斜移
            return 2;
        }
        
        // 看怎麼轉
        if (nd == direction){} // 不轉
        else if (nd - direction == 1 || nd - direction == -3){ // 右轉
            rightCount++;}
        else if (nd - direction == -1 || nd - direction == 3){ // 左轉
            leftCount++;}
        else{ // 迴轉
            rotationCount++;}
        
        // 轉完處理
        direction = nd;
        x = nx;
        y = ny;
    }
    
    cout << leftCount << " "
         << rightCount << " "
         << rotationCount;
    return 0;
}