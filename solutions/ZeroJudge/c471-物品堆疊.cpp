#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item{
    int w, t;
};

bool cmp(const Item &item1, const Item &item2){  // compare的縮寫
    return item1.w * item2.t < item2.w * item1.t;
}

int main(){
    //// initialize ////
    int N;
    cin >> N;
    
    vector<Item> items(N);
    for (int i = 0; i < N; i++) cin >> items[i].w;
    for (int i = 0; i < N; i++) cin >> items[i].t;
    
    long long totalCost = 0;
    long long weightCurrent = 0;
    
    //// main ////
    sort(items.begin(), items.end(), cmp);
    for (int i = 0; i < N; i++){
        totalCost += weightCurrent * items[i].t;
        weightCurrent += items[i].w;
    }
    
    //// output ////
    cout << totalCost << endl;
    
    return 0;
}