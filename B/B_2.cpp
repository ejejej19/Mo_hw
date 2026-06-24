#include <iostream>

using namespace std;

void addOne(int* p) {
    *p = *p + 1;
}

int main() {
    int x = 10;
    addOne(&x);

    cout << "Program output: " << x << endl;

    return 0;
}
