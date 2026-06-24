#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    double rate = 0.05;

    auto df = [&rate](int t) {
        return 1.0 / pow(1.0 + rate, t);
    };

    rate = 0.10;

    cout << fixed << setprecision(10);
    cout << "df(1) = " << df(1) << endl;

    return 0;
}
