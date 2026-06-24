#include <iostream>

using namespace std;

double forwardPayoff(double spot, double strike) {
    return spot - strike;
}

double callPayoff(double spot, double strike) {
    return spot > strike ? spot - strike : 0.0;
}

double payoff(double spot, double strike,
              double (*payoffFunc)(double, double)) {
    return payoffFunc(spot, strike);
}

int main() {
    cout << "Call payoff at spot 120 = " << payoff(120.0, 100.0, callPayoff) << endl;
    cout << "Call payoff at spot 80  = " << payoff(80.0, 100.0, callPayoff) << endl;

    return 0;
}
