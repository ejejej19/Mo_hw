#include <iostream>

using namespace std;

void f(long x) {
    cout << "long: " << x << endl;
}

void f(double x) {
    cout << "double: " << x << endl;
}

int main() {
    // f(10);
    f(10L);
    f(10.0);

    return 0;
}
