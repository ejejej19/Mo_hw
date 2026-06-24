#include <iostream>

using namespace std;

int main() {
    int x = 10;
    int& ref = x;
    ref = 20;

    cout << "Program output: " << x << endl;
    
    return 0;
}
