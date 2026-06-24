#include <iostream>

using namespace std;

int main() {
    double cashflows[3] = {100.0, 100.0, 1100.0};
    double sum = 0.0;

    for (int i = 0; i < 3; i++) {
        sum += *(cashflows + i);
    }

    cout << "Program output: " << sum << endl;
    
    return 0;
}
