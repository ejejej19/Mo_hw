#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double x = 0.1 + 0.2;
    double epsilon = 1e-10;

    cout << fixed << setprecision(17);
    cout << "A2. Floating-point comparison" << endl;
    cout << "x = " << x << endl;

    if (x == 0.3) {
        cout << "x == 0.3: Equal" << endl;
    } else {
        cout << "x == 0.3: Not equal" << endl;
    }

    if (fabs(x - 0.3) < epsilon) {
        cout << "fabs(x - 0.3) < epsilon: close enough" << endl;
    } else {
        cout << "fabs(x - 0.3) < epsilon: not close enough" << endl;
    }

    cout << endl;
    cout << "1. The program does not always safely output Equal." << endl;
    cout << "2. Decimal values such as 0.1 and 0.2 cannot be represented exactly" << endl;
    cout << "   in binary floating-point format." << endl;
    cout << "3. Use a tolerance, for example fabs(x - 0.3) < epsilon." << endl;

    return 0;
}
