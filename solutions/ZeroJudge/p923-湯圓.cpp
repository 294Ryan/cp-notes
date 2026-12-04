    #include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    int a = 0;
    int b = 0;
    for (int i = 0; i < n; i++){
        int temp;
        cin >> temp;
        a += temp;
        cin >> temp;
        b += temp;
    }
    
    if (a%10 == 0) cout << a/10 << " " << "0";
    else           cout << a/10+1 << " " << (a/10+1)*10-a;
    cout << "\n";
    if (b%10 == 0) cout << b/10 << " " << "0";
    else           cout << b/10+1 << " " << (b/10+1)*10-b;
    cout << "\n";

    return 0;
}
