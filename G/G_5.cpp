#include <iostream>

using namespace std;

double squareFunction(double x) {
    return x * x;
}

int main() {
    auto squareLambda = [](double x) {
        return x * x;
    };

    cout << "Regular function result = " << squareFunction(3.0) << endl;
    cout << "Lambda result = " << squareLambda(3.0) << endl;

    return 0;
}
