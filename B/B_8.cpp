#include <iostream>

using namespace std;

void addOne(int& x) {
    x = x + 1;
}

int main() {
    int a = 10;
    addOne(a);

    cout << "Program output: " << a << endl;

    return 0;
}
