#include <iostream>

using namespace std;

int main() {
    int years = 3;
    int freq = 2;
    int n = years * freq;
    int count = 0;

    for (int i = 1; i < n; ++i) {
        ++count;
    }

    cout << "1. n = " << n << endl;
    cout << "2. The loop executes " << count << " times." << endl;
    cout << "3. It does not process the final period, i = 6." << endl;
    cout << "4. In bond cash-flow calculation, this can omit the last coupon and principal repayment, making the bond price too low." << endl;

    return 0;
}
