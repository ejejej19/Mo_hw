#include <iostream>

using namespace std;

int main() {
    auto isPositive = [](double x) {
        return x > 0.0;
    };

    cout << boolalpha;
    cout << "isPositive(3.0)  = " << isPositive(3.0) << endl;
    cout << "isPositive(-2.0) = " << isPositive(-2.0) << endl;

    return 0;
}
