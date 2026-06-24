# D. Lambda 表達式基礎

> 本部分共 6 題，題目要求任選 2 題作答。以下整理 D1 到 D6 的完整中文答案。

---

## D1. Lambda 基本語法

```cpp
auto square = [](double x) {
    return x * x;
};

cout << square(3.0) << endl;
```

1. `auto square` 宣告一個名稱為 `square` 的變數。Lambda 的實際型別由編譯器產生，因此使用 `auto` 讓編譯器自動推導型別。
2. `[]` 是 capture list（捕捉列表），用來指定 lambda 是否要使用外部作用域中的變數。空的 `[]` 表示不捕捉外部變數。
3. `(double x)` 是參數列表，表示 lambda 接收一個 `double` 型別的參數 `x`。
4. `return x * x;` 是 lambda 的函式主體，計算並回傳 `x` 的平方。
5. `square(3.0)` 的結果為 `9.0`，一般輸出會顯示 `9`。

---

## D2. Lambda 用於折現因子

折現因子公式：

```text
DF = 1 / (1 + r)^t
```

Lambda 寫法：

```cpp
#include <cmath>

auto discountFactor = [](double r, double t) {
    return 1.0 / pow(1.0 + r, t);
};
```

計算 `r = 0.05`、`t = 2`：

```cpp
double df = discountFactor(0.05, 2.0);
cout << df << endl;
```

計算結果約為：

```text
0.9070294785
```

此 lambda 接收利率 `r` 和期間 `t`，並直接回傳折現因子。

---

## D3. Capture by value

```cpp
double rate = 0.05;

auto df = [rate](int t) {
    return 1.0 / pow(1.0 + rate, t);
};

rate = 0.10;
cout << df(1) << endl;
```

1. Lambda 捕捉的變數是 `rate`。
2. `[rate]` 表示 capture by value，也就是捕捉 `rate` 當時的值並保存一份副本。
3. 外部的 `rate` 後來改成 `0.10`，不會影響 lambda 內已經保存的副本。
4. `df(1)` 使用的是原本的 5% 利率，結果為：

```text
1 / 1.05 = 0.9523809524
```

Capture by value 適合需要固定當下參數、不希望之後外部修改影響計算規則的情況。

---

## D4. Capture by reference

```cpp
double rate = 0.05;

auto df = [&rate](int t) {
    return 1.0 / pow(1.0 + rate, t);
};

rate = 0.10;
cout << df(1) << endl;
```

1. `[&rate]` 表示 capture by reference。
2. `rate` 改成 `0.10` 後會影響 `df(1)`，因為 lambda 使用的是外部 `rate` 本身，而不是舊值的副本。結果為：

```text
1 / 1.10 = 0.9090909091
```

3. 優點是外部利率更新後，不需要重新建立 lambda，它會自動使用最新值。這對動態調整參數的計算很有彈性。
4. 風險是外部變數可能在不明顯的地方被修改，造成計算結果改變。如果 lambda 的生命週期超過被捕捉變數，也可能產生 dangling reference。

---

## D5. Lambda 與條件判斷

```cpp
auto isPositive = [](double x) {
    return x > 0.0;
};

cout << isPositive(3.0) << endl;
cout << isPositive(-2.0) << endl;
```

1. `isPositive` 用來判斷輸入值是否大於 `0.0`，回傳型別為 `bool`。
2. 未使用 `boolalpha` 時，兩行分別輸出：

```text
1
0
```

`1` 代表 `true`，`0` 代表 `false`。若先使用 `cout << boolalpha;`，則會輸出 `true` 與 `false`。
3. 在金融資料篩選中，可以用這類 lambda 找出正報酬、正現金流、獲利交易、正價格，或符合特定風險條件的資料。

---

## D6. Lambda 與一般函式比較

一般函式：

```cpp
double square(double x) {
    return x * x;
}
```

Lambda：

```cpp
auto square = [](double x) {
    return x * x;
};
```

1. 兩者都可以接收一個 `double`，並回傳其平方。
2. Lambda 可以直接寫在使用位置附近、不一定需要另外命名函式，而且能捕捉外部變數，因此適合短小且只在局部使用的計算規則。
3. STL 演算法常需要傳入比較、篩選或轉換規則。Lambda 可以簡潔地表示這些規則，並作為參數傳入演算法。
4. 學習 STL 時，常會搭配 `sort`、`find_if`、`count_if`、`for_each` 等演算法使用 lambda，因此理解 lambda 是使用現代 C++ 和 STL 的重要基礎。
