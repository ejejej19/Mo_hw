#include <iostream>

using namespace std;

double square(double x) {
    return x * x;
}

double half(double x) {
    return x / 2.0;
}

double apply(double x, double (*func)(double)) {
    return func(x);
}

int main() {
    cout << "apply(4.0, square) = " << apply(4.0, square) << endl;
    cout << "apply(4.0, half)   = " << apply(4.0, half) << endl;

    return 0;
}
