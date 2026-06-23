#include <iostream>

using namespace std;

int main() {
    double r1 = 5 / 100;
    double r2 = 5.0 / 100;

    cout << "A1. Integer division and financial calculation error" << endl;
    cout << "r1 = " << r1 << endl;
    cout << "r2 = " << r2 << endl;
    cout << endl;

    cout << "1. r1 outputs 0, and r2 outputs 0.05." << endl;
    cout << "2. 5 / 100 uses integer division first, so the fractional part is discarded." << endl;
    cout << "   5.0 / 100 uses floating-point division, so the result keeps decimals." << endl;
    cout << "3. In finance, this may turn a 5% rate into 0%, causing wrong bond prices," << endl;
    cout << "   present values, yields, or returns." << endl;

    return 0;
}
