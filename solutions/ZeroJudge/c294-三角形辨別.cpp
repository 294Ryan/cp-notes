#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int sides[3];
    for (int i = 0; i < 3; i++){
        cin >> sides[i];
    }
    sort(sides, sides + 3);
    
    int a = sides[0];
    int b = sides[1];
    int c = sides[2];

    cout << a << " ";
    cout << b << " ";
    cout << c << endl;

    if (a + b <= c){
        cout << "No";
    }else if (a * a + b * b < c * c){
        cout << "Obtuse";
    }else if (a * a + b * b == c * c){
        cout << "Right";
    }else{
        cout << "Acute";
    }
    
    return 0;
}