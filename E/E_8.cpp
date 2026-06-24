#include <iostream>

using namespace std;

void g(const double& x) {
    cout << "const lvalue reference: " << x << endl;
}

void g(double&& x) {
    cout << "rvalue reference: " << x << endl;
}

int main() {
    double r = 0.05;

    g(r);
    g(0.05);
    g(r + 0.01);

    return 0;
}
