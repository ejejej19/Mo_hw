#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double cashflow = 100.0;
    double y = 0.06;
    int m = 2;
    int i = 3;

    double pv = cashflow / pow(1.0 + y / m, i);

    cout << fixed << setprecision(10);
    cout << "A3. pow() and discounting formula" << endl;
    cout << "PV = " << pv << endl;
    cout << endl;

    cout << "1. Correct code: double pv = cashflow / pow(1.0 + y / m, i);" << endl;
    cout << "2. In C++, ^ is bitwise XOR, not exponentiation. Use pow() for powers." << endl;
    cout << "3. If m is the number of coupon periods per year, y / m is the yield" << endl;
    cout << "   per period, so it should be used for each discounting period." << endl;

    return 0;
}
