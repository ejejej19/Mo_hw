#include <iostream>

using namespace std;

void f1(double x) {
    x = x + 1.0;
}

void f2(double& x) {
    x = x + 1.0;
}

int main() {
    double rate = 0.05;

    f1(rate);
    cout << "After f1(rate): " << rate << endl;

    f2(rate);
    cout << "After f2(rate): " << rate << endl;

    return 0;
}
