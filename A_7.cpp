#include <iostream>

using namespace std;

int main() {
    cout << "A7. Function design for financial formulas" << endl;
    cout << endl;

    cout << "The function" << endl;
    cout << "double bondPrice(double face, double couponRate, int years, int freq, double y);" << endl;
    cout << "is better than putting all calculations in main() for these reasons:" << endl;
    cout << endl;

    cout << "1. Readability: the name bondPrice shows the purpose of the calculation." << endl;
    cout << "2. Reuse: the same function can price many bonds with different inputs." << endl;
    cout << "3. Debugging: pricing errors can be checked inside one function." << endl;
    cout << "4. Testing: known inputs can be passed to the function and compared with" << endl;
    cout << "   expected prices." << endl;
    cout << "5. Formula mapping: the parameters match financial concepts such as face," << endl;
    cout << "   couponRate, years, freq, and yield." << endl;

    return 0;
}
