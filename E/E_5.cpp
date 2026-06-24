#include <iostream>

using namespace std;

void f(int& x) {
    cout << "lvalue reference: " << x << endl;
}

void f(int&& x) {
    cout << "rvalue reference: " << x << endl;
}

int main() {
    int a = 10;

    f(a);
    f(10);

    return 0;
}
