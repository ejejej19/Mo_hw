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

    return 0;
}
