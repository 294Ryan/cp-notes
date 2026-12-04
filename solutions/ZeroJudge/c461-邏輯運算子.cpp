#include <iostream>
using namespace std;

bool _and(int a, int b){
    return a && b;
}

bool _or(int a, int b){
    return a || b;
}

bool _xor(int a, int b){
    if (_or(a, b)){
        if (_and(a, b)){
            return false;
        }
        return true;
    }
    return false;
}

int main(){
    int a, b, goal;
    cin >> a >> b >> goal;
    
    bool any = false;
    
    if (_and(a, b) == goal){
        cout << "AND" << endl;
        any = true;
    }    
    if (_or(a, b) == goal){
        cout << "OR" << endl;
        any = true;
    }
    if (_xor(a, b) == goal){
        cout << "XOR" << endl;
        any = true;
    }
    if (!any){
        cout << "IMPOSSIBLE" << endl;
    }
    return 0;
}