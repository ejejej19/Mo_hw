#include <iostream>

using namespace std;

double add(double x, double y) {
    return x + y;
}

double subtract(double x, double y) {
    return x - y;
}

double multiply(double x, double y) {
    return x * y;
}

int main() {
    double (*ops[3])(double, double) = {add, subtract, multiply};

    cout << "ops[0] = " << ops[0](3.0, 2.0) << endl;
    cout << "ops[1] = " << ops[1](3.0, 2.0) << endl;
    cout << "ops[2] = " << ops[2](3.0, 2.0) << endl;

    return 0;
}
