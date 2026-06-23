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

    return 0;
}
