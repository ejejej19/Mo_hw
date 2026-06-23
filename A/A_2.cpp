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

    return 0;
}
