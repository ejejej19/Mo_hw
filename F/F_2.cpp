#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

double compoundDiscount(double cashflow, double rate, int t) {
    return cashflow / pow(1.0 + rate, t);
}

double calculate(double cashflow, double rate, int t,
                 double (*func)(double, double, int)) {
    return func(cashflow, rate, t);
}

int main() {
    double result = calculate(1000.0, 0.05, 2, compoundDiscount);

    cout << fixed << setprecision(10);
    cout << "Result = " << result << endl;

    return 0;
}
