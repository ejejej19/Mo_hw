#include <iostream>

using namespace std;

int main() {
    int* p = nullptr;

    if (p != nullptr) {
        cout << *p << endl;
    } else {
        cout << "p is nullptr, so it is not safe to dereference it." << endl;
    }

    return 0;
}
