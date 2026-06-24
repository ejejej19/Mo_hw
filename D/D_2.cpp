#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    auto discountFactor = [](double r, double t) {
        return 1.0 / pow(1.0 + r, t);
    };

    double result = discountFactor(0.05, 2.0);

    cout << fixed << setprecision(10);
    cout << "DF = " << result << endl;

    return 0;
}
