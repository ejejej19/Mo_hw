#include <iostream>

using namespace std;

void printRate(int r) {
    cout << "int: " << r << endl;
}

void printRate(double r) {
    cout << "double: " << r << endl;
}

int main() {
    printRate(5);
    printRate(5.0);
    printRate(5 / 100);
    printRate(5.0 / 100);

    return 0;
}
