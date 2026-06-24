#include <iostream>

using namespace std;

double square(double x) {
    return x * x;
}

int main() {
    double (*fp)(double) = nullptr;

    if (fp != nullptr) {
        cout << fp(3.0) << endl;
    } else {
        cout << "fp is nullptr, so it cannot be called." << endl;
    }

    fp = square;
    if (fp != nullptr) {
        cout << "fp is not nullptr, fp(3.0) = " << fp(3.0) << endl;
    }

    return 0;
}
