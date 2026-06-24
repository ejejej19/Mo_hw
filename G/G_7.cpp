#include <iostream>

using namespace std;

bool isPositive(double x) {
    return x > 0.0;
}

bool isLargeLoss(double x) {
    return x < -100.0;
}

int countByCondition(double values[], int n, bool (*condition)(double)) {
    int count = 0;

    for (int i = 0; i < n; ++i) {
        if (condition(values[i])) {
            ++count;
        }
    }

    return count;
}

int main() {
    double values[] = {50.0, -20.0, -150.0, 80.0, -200.0};
    int n = 5;

    cout << "Positive values = " << countByCondition(values, n, isPositive) << endl;
    cout << "Large losses = " << countByCondition(values, n, isLargeLoss) << endl;

    return 0;
}
