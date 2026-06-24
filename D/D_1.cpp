#include <iostream>

using namespace std;

int main() {
    auto square = [](double x) {
        return x * x;
    };

    cout << "square(3.0) = " << square(3.0) << endl;

    return 0;
}
