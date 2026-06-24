#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

double simpleDiscount(double cashflow, double rate, int t) {
    return cashflow / (1.0 + rate * t);
}

double compoundDiscount(double cashflow, double rate, int t) {
    return cashflow / pow(1.0 + rate, t);
}

double calculatePV(double cashflow, double rate, int t,
                   double (*discountFunc)(double, double, int)) {
    return discountFunc(cashflow, rate, t);
}

int main() {
    cout << fixed << setprecision(10);
    cout << "Simple PV   = " << calculatePV(1000.0, 0.05, 2, simpleDiscount) << endl;
    cout << "Compound PV = " << calculatePV(1000.0, 0.05, 2, compoundDiscount) << endl;

    return 0;
}
