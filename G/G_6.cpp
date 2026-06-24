#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double rate = 0.05;

    auto discountByValue = [rate](double cashflow, int t) {
        return cashflow / pow(1.0 + rate, t);
    };

    auto discountByReference = [&rate](double cashflow, int t) {
        return cashflow / pow(1.0 + rate, t);
    };

    rate = 0.10;

    cout << fixed << setprecision(10);
    cout << "Capture by value result     = " << discountByValue(1000.0, 1) << endl;
    cout << "Capture by reference result = " << discountByReference(1000.0, 1) << endl;

    return 0;
}
