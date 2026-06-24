#include <iostream>

using namespace std;

int main() {
    int x = 10;
    int* p = &x;

    cout << "Program output: " << *p << endl;

    return 0;
}
