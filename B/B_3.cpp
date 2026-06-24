#include <iostream>

using namespace std;

int main() {
    double cashflows[3] = {100.0, 100.0, 1100.0};

    cout << "cashflows = " << cashflows << endl;
    cout << "&cashflows[0] = " << &cashflows[0] << endl;
    cout << "cashflows[1] = " << cashflows[1] << endl;

    return 0;
}
