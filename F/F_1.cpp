#include <iostream>

using namespace std;

double square(double x) {
    return x * x;
}

int main() {
    double (*fp)(double) = square;

    cout << "fp(3.0) = " << fp(3.0) << endl;

    return 0;
}
