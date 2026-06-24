# G. 非 template 的泛函設計觀念

> 本部分共 8 題，題目要求任選 2 題作答。本部分不使用 template，重點是理解「將計算規則當成參數」。

---

## G1. 將函式當成參數

```cpp
double apply(double x, double (*func)(double)) {
    return func(x);
}
```

1. `func` 是函數指標參數，指向接收一個 `double` 並回傳 `double` 的函式。
2. `apply(4.0, square)` 的輸出為 `16`。
3. `apply(4.0, half)` 的輸出為 `2`。
4. 呼叫者將 `square` 或 `half` 傳給 `apply()`，因此傳入的不只是資料 `4.0`，也包含要使用的計算規則。
5. `apply()` 不需要把公式寫死。同一個函式可以套用不同規則，減少重複程式碼，也方便新增其他計算方式。

---

## G2. 折現公式作為參數

1. `discountFunc` 的型別是：

```cpp
double (*discountFunc)(double, double, int)
```

它指向接收 `cashflow`、`rate`、`t`，並回傳 `double` 的函式。

2. `simpleDiscount()` 使用單利折現：

```text
cashflow / (1 + rate * t)
```

`compoundDiscount()` 使用複利折現：

```text
cashflow / (1 + rate)^t
```

3. 使用單利折現：

```cpp
calculatePV(1000.0, 0.05, 2, simpleDiscount);
```

4. 使用複利折現：

```cpp
calculatePV(1000.0, 0.05, 2, compoundDiscount);
```

5. `calculatePV()` 不依賴特定公式。更換函數參數即可更換折現規則，因此程式較容易擴充、測試與比較不同模型。

---

## G3. Payoff function 作為參數

1. `payoffFunc` 是函數指標，代表要使用的 payoff 計算規則。
2. Forward payoff 是 `spot - strike`，可以是負值；call payoff 是 `max(spot - strike, 0.0)`，最低為 0。
3. `optionValue(120, 100, callPayoff)` 的結果為 `20`。
4. `optionValue(80, 100, callPayoff)` 的結果為 `0`。
5. 呼叫者可以傳入 `forwardPayoff` 或 `callPayoff` 切換策略，而不需修改 `optionValue()`。這是將演算法與具體策略分離的前導概念。

---

## G4. 二分法中的目標函式

1. `func` 是函數指標，代表二分法要尋找零點的目標函式。
2. 如果直接把 `x * x - 2.0` 寫在 `bisection()` 中，二分法就只能解這個方程式。傳入函式後，同一套數值方法可以解不同方程式。
3. `bisection(0, 2, f)` 尋找 `x^2 - 2 = 0` 的根，也就是近似求 `sqrt(2)`。
4. 若要求 YTM，`func(y)` 應表示「以殖利率 `y` 計算的債券價格減去市場價格」。找到 `func(y) = 0` 時的 `y` 即為 YTM。
5. 這種寫法將數值方法和金融模型分離，使二分法更容易重複使用、測試與擴充。

---

## G5. 函數指標與 lambda 的比較

1. 一般函式和 lambda 都能接收 `double x` 並回傳 `x * x`。
2. `double square(double x) { ... }` 是一般具名函式。
3. `auto square = [](double x) { ... };` 是 lambda。
4. Lambda 可以直接寫在使用位置附近、不一定需要全域名稱，也可以捕捉外部變數。
5. 局部計算規則通常很短，而且只在某個區塊使用。Lambda 讓規則與使用位置放在一起，較容易閱讀，也避免建立只使用一次的全域函式。

---

## G6. 捕捉外部變數的 lambda

```cpp
double rate = 0.05;
auto discount = [rate](double cashflow, int t) {
    return cashflow / pow(1.0 + rate, t);
};
```

1. Lambda 捕捉了外部變數 `rate`。
2. `[rate]` 是 capture by value。
3. `rate` 後來改成 `0.10`，不會影響 lambda 中已保存的副本。
4. 此程式使用 5%，所以 `discount(1000.0, 1)` 約為 `952.3809524`。
5. 若改成 `[&rate]`，lambda 會使用外部變數目前的值，因此會使用 10%，結果約為 `909.0909091`。

---

## G7. 函式作為篩選條件

1. `condition` 是函數指標，指向接收一個 `double` 並回傳 `bool` 的條件函式。
2. `countByCondition()` 逐一檢查陣列元素，計算有多少元素符合傳入條件。
3. 傳入 `isPositive` 時，會計算大於 0 的資料筆數。
4. 傳入 `isLargeLoss` 時，會計算小於 `-100.0` 的重大損失筆數。
5. 金融風險分析可以用相同函式統計正報酬、負報酬、大額損失、超過風險限額的部位或其他異常事件。只要更換條件函式，就能重複使用同一套掃描邏輯。

---

## G8. 非 template 泛函設計的限制

```cpp
double apply(double x, double (*func)(double));
```

1. 此函式只能接受「輸入一個 `double` 並回傳 `double`」的函式。
2. 它不能直接接受輸入參數為 `int` 的函式，因為函數指標型別不相同。
3. 它不能直接接受回傳 `bool` 的函式，因為回傳型別不相同。
4. 函數指標要求函式 signature 相容，因此這個設計仍被限制在固定的參數與回傳型別。
5. 若未來要讓同一套程式處理更多型別、lambda 或其他 callable object，需要學習 template、generic programming，以及 STL 中的泛型演算法。
