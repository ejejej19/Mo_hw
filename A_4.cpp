#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double coupon = 30.0;
    double y = 0.06;
    int freq = 2;
    int n = 6;

    double price = 0.0;

    for (int i = 1; i <= n; ++i) {
        double pv = coupon / pow(1.0 + y / freq, i);
        price += pv;
    }

    cout << fixed << setprecision(10);
    cout << "A4. Accumulator initialization" << endl;
    cout << "Initialized coupon PV sum = " << price << endl;
    cout << endl;

    cout << "1. The original code has a potential error because price is not initialized." << endl;
    cout << "2. price is an accumulator, so it must start from a known value such as 0.0." << endl;
    cout << "3. Correct code: double price = 0.0; before the loop." << endl;

    return 0;
}
