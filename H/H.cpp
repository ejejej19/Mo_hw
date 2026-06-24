#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

double presentValue(double cashflow, double rate, int period) {
    return cashflow / pow(1.0 + rate, period);
}

double bondPrice(double face, double couponRate, int years, int freq, double y) {
    int totalPeriods = years * freq;
    double coupon = face * couponRate / freq;
    double periodRate = y / freq;
    double price = 0.0;

    for (int period = 1; period <= totalPeriods; ++period) {
        double cashflow = coupon;

        if (period == totalPeriods) {
            cashflow += face;
        }

        price += presentValue(cashflow, periodRate, period);
    }

    return price;
}

int main() {
    char studentId[50];

    cout << "Enter Student ID: ";
    cin >> studentId;

    int length = 0;
    int digitSum = 0;
    bool valid = true;

    while (studentId[length] != '\0') {
        if (studentId[length] < '0' || studentId[length] > '9') {
            valid = false;
        } else {
            digitSum += studentId[length] - '0';
        }
        ++length;
    }

    if (!valid || length < 3) {
        cout << "Student ID must contain at least three digits only." << endl;
        return 1;
    }

    int S = (studentId[length - 3] - '0') * 100
          + (studentId[length - 2] - '0') * 10
          + (studentId[length - 1] - '0');
    int L = studentId[length - 1] - '0';
    int D = digitSum;

    double face = 100000.0 + S * 10.0;
    double couponRate = 0.02 + L * 0.002;
    int years = 2 + (L % 4);

    int freq;
    if (L % 3 == 0) {
        freq = 1;
    } else if (L % 3 == 1) {
        freq = 2;
    } else {
        freq = 4;
    }

    double ytm = 0.015 + D * 0.001;
    int totalPeriods = years * freq;
    double coupon = face * couponRate / freq;
    double periodRate = ytm / freq;

    cout << fixed << setprecision(2);
    cout << endl;
    cout << "Student ID: " << studentId << endl;
    cout << "Face Value: " << face << endl;
    cout << "Coupon Rate: " << couponRate * 100.0 << "%" << endl;
    cout << "Years: " << years << endl;
    cout << "Frequency: " << freq << endl;
    cout << "YTM: " << ytm * 100.0 << "%" << endl;
    cout << endl;

    cout << left
         << setw(10) << "Period"
         << setw(18) << "Cash Flow"
         << setw(18) << "Present Value" << endl;

    for (int period = 1; period <= totalPeriods; ++period) {
        double cashflow = coupon;

        if (period == totalPeriods) {
            cashflow += face;
        }

        double pv = presentValue(cashflow, periodRate, period);

        cout << left
             << setw(10) << period
             << setw(18) << cashflow
             << setw(18) << pv << endl;
    }

    double price = bondPrice(face, couponRate, years, freq, ytm);
    cout << endl;
    cout << "Bond Price: " << price << endl;

    return 0;
}
