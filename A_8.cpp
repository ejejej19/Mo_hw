#include <iostream>

using namespace std;

int main() {
    cout << "A8. Compilable code does not guarantee correct finance" << endl;
    cout << endl;

    cout << "A compiler mainly checks syntax and types. It does not know whether" << endl;
    cout << "the financial formula, period, yield convention, or modeling assumption" << endl;
    cout << "is correct." << endl;
    cout << endl;

    cout << "Examples of errors that may still compile:" << endl;
    cout << "1. Integer division: double r = 5 / 100; gives 0 instead of 0.05." << endl;
    cout << "2. Wrong parentheses: CF / 1.0 + y / freq is not CF / (1 + y/freq)." << endl;
    cout << "3. Off-by-one loops may skip the final cash-flow period." << endl;
    cout << "4. Uninitialized accumulators may start from an unknown value." << endl;
    cout << "5. Annual yield may be used directly when period yield y / freq is needed." << endl;
    cout << "6. Floating-point numbers may be compared with == instead of a tolerance." << endl;
    cout << endl;

    cout << "Therefore, successful compilation does not prove that the financial" << endl;
    cout << "calculation is correct." << endl;

    return 0;
}
