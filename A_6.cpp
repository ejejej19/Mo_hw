#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double cashflow = 100.0;
    double y = 0.06;
    int freq = 2;

    double wrongPv = cashflow / 1.0 + y / freq;
    double correctPv = cashflow / (1.0 + y / freq);

    cout << fixed << setprecision(10);
    cout << "A6. Operator precedence and formula conversion" << endl;
    cout << "Wrong expression result   = " << wrongPv << endl;
    cout << "Correct expression result = " << correctPv << endl;
    cout << endl;

    cout << "1. cashflow / 1.0 + y / freq is not equal to CF / (1 + y/freq)." << endl;
    cout << "2. The actual order is (cashflow / 1.0) + (y / freq)." << endl;
    cout << "3. Correct code: double pv = cashflow / (1.0 + y / freq);" << endl;

    return 0;
}
