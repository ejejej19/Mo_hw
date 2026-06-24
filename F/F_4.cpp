#include <iomanip>
#include <iostream>

using namespace std;

double f(double x) {
    return x * x - 2.0;
}

double bisection(double low, double high, double (*func)(double)) {
    double mid = 0.0;

    for (int i = 0; i < 100; ++i) {
        mid = (low + high) / 2.0;
        if (func(low) * func(mid) <= 0.0) {
            high = mid;
        } else {
            low = mid;
        }
    }

    return mid;
}

int main() {
    double root = bisection(0.0, 2.0, f);

    cout << fixed << setprecision(10);
    cout << "Root = " << root << endl;

    return 0;
}
