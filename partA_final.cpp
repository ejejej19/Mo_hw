#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

double presentValue(double cashflow, double y, int freq, int period) {
    return cashflow / pow(1.0 + y / freq, period);
}

double bondPrice(double face, double couponRate, int years, int freq, double y) {
    int n = years * freq;
    double coupon = face * couponRate / freq;
    double price = 0.0;

    for (int i = 1; i <= n; ++i) {
        double cashflow = coupon;
        if (i == n) {
            cashflow += face;
        }
        price += presentValue(cashflow, y, freq, i);
    }

    return price;
}

void demoA1() {
    cout << "A1. Integer division and financial calculation error\n";

    double r1 = 5 / 100;
    double r2 = 5.0 / 100;

    cout << "r1 = " << r1 << '\n';
    cout << "r2 = " << r2 << '\n';

    /*
    Answers:
    1. r1 outputs 0, and r2 outputs 0.05.
    2. In 5 / 100, both operands are integers, so C++ performs integer
       division first. The fractional part is discarded before assigning the
       result to double. In 5.0 / 100, one operand is double, so floating-point
       division is used.
    3. If this happens in interest-rate or yield calculations, a rate such as
       5% may accidentally become 0%. Bond prices, present values, returns, and
       risk measures may therefore be seriously overstated or understated.
    */
}

void demoA2() {
    cout << "\nA2. Floating-point comparison\n";

    double x = 0.1 + 0.2;

    if (x == 0.3) {
        cout << "x == 0.3 gives: Equal\n";
    } else {
        cout << "x == 0.3 gives: Not equal\n";
    }

    double epsilon = 1e-10;
    if (fabs(x - 0.3) < epsilon) {
        cout << "fabs(x - 0.3) < epsilon gives: close enough\n";
    } else {
        cout << "fabs(x - 0.3) < epsilon gives: not close enough\n";
    }

    /*
    Answers:
    1. The program does not always safely output Equal. On common systems it
       outputs Not equal.
    2. Decimal values such as 0.1 and 0.2 cannot be represented exactly in
       binary floating-point format, so the computed value may be slightly
       different from 0.3.
    3. Compare the absolute difference with a small tolerance:
       if (fabs(x - 0.3) < epsilon) { ... }
    */
}

void demoA3() {
    cout << "\nA3. pow() and discounting formula\n";

    double cashflow = 100.0;
    double y = 0.06;
    int m = 2;
    int i = 3;

    double pv = cashflow / pow(1.0 + y / m, i);
    cout << "PV = " << pv << '\n';

    /*
    Answers:
    1. Correct C++ code:
       double pv = cashflow / pow(1.0 + y / m, i);
    2. The ^ operator in C++ is bitwise XOR, not exponentiation. Use pow() from
       <cmath> for powers.
    3. If m is the number of coupon periods per year, y is an annual yield.
       Dividing y by m converts the annual yield to the yield per period.
    */
}

void demoA4() {
    cout << "\nA4. Accumulator initialization\n";

    double coupon = 30.0;
    double y = 0.06;
    int freq = 2;
    int n = 6;

    double price = 0.0;
    for (int i = 1; i <= n; ++i) {
        double pv = coupon / pow(1.0 + y / freq, i);
        price += pv;
    }

    cout << "Initialized coupon PV sum = " << price << '\n';

    /*
    Answers:
    1. The original code declares double price; without assigning an initial
       value. Using price += pv then reads an uninitialized variable.
    2. price must be initialized because an accumulator needs a known starting
       value, usually 0.0.
    3. Correct form:
       double price = 0.0;
       for (int i = 1; i <= n; ++i) {
           double pv = coupon / pow(1.0 + y / freq, i);
           price += pv;
       }
    */
}

void demoA5() {
    cout << "\nA5. Off-by-one error\n";

    int years = 3;
    int freq = 2;
    int n = years * freq;
    int count = 0;

    for (int i = 1; i < n; ++i) {
        ++count;
    }

    cout << "n = " << n << '\n';
    cout << "loop count with i < n = " << count << '\n';

    /*
    Answers:
    1. n = years * freq = 3 * 2 = 6.
    2. The loop runs for i = 1, 2, 3, 4, 5, so it executes 5 times.
    3. It does not process the final period i = 6.
    4. In bond cash-flow calculation, the last coupon and possibly the face
       value repayment may be omitted, causing the bond price to be too low.
    */
}

void demoA6() {
    cout << "\nA6. Operator precedence and formula conversion\n";

    double cashflow = 100.0;
    double y = 0.06;
    int freq = 2;

    double wrongPv = cashflow / 1.0 + y / freq;
    double correctPv = cashflow / (1.0 + y / freq);

    cout << "wrong expression result   = " << wrongPv << '\n';
    cout << "correct expression result = " << correctPv << '\n';

    /*
    Answers:
    1. double pv = cashflow / 1.0 + y / freq; is not equal to
       PV = CF / (1 + y/freq).
    2. Division is evaluated before addition, so the expression is:
       (cashflow / 1.0) + (y / freq)
    3. Correct form:
       double pv = cashflow / (1.0 + y / freq);
    */
}

void demoA7() {
    cout << "\nA7. Function design for financial formulas\n";

    double price = bondPrice(1000.0, 0.06, 3, 2, 0.05);
    cout << "Sample bond price = " << price << '\n';

    /*
    Answers:
    The function
       double bondPrice(double face, double couponRate, int years, int freq,
                        double y);
    is better than writing everything in main():

    1. Readability: the name bondPrice explains the purpose of the calculation.
    2. Reuse: the same function can price many bonds with different inputs.
    3. Debugging: errors can be isolated inside the pricing function.
    4. Testing: known inputs can be passed to the function and compared with
       expected prices.
    5. Formula mapping: the parameters match financial concepts, making the
       program closer to the bond-pricing formula.
    */
}

void demoA8() {
    cout << "\nA8. Compilable code does not guarantee correct finance\n";
    cout << "A compiler checks syntax and types, not financial meaning.\n";

    /*
    Answers:
    A program can compile successfully but still produce incorrect financial
    results. Examples:

    1. Integer division: 5 / 100 becomes 0 instead of 0.05.
    2. Wrong formula parentheses: CF / 1.0 + y / freq is not CF / (1 + y/freq).
    3. Off-by-one loops: the final cash-flow period may be skipped.
    4. Uninitialized accumulators: price += pv may start from an unknown value.
    5. Using annual yield directly instead of period yield y / freq.
    6. Comparing floating-point numbers with == when a tolerance is needed.

    These are logical or financial-modeling errors. The compiler usually cannot
    know the intended financial formula.
    */
}

int main() {
    cout << fixed << setprecision(10);

    demoA1();
    demoA2();
    demoA3();
    demoA4();
    demoA5();
    demoA6();
    demoA7();
    demoA8();

    return 0;
}
