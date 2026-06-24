# F. 函數指標與 Callback

> 本部分共 8 題，題目要求任選 3 題作答。以下整理 F1 到 F8 的完整中文答案。

---

## F1. 函數指標基本語法

```cpp
double square(double x) {
    return x * x;
}

double (*fp)(double) = square;
cout << fp(3.0) << endl;
```

1. `square` 是一個函式，接收一個 `double`，並回傳一個 `double`。
2. `fp` 是函數指標，裡面存放可相容函式的位址。
3. `double (*fp)(double)` 表示 `fp` 指向一個「接收一個 `double` 參數並回傳 `double`」的函式。
4. `fp(3.0)` 等價於 `square(3.0)`，也可以寫成 `(*fp)(3.0)`。
5. 程式輸出為 `9`。

---

## F2. 函數指標與折現規則

```cpp
double calculate(double cashflow, double rate, int t,
                 double (*func)(double, double, int)) {
    return func(cashflow, rate, t);
}
```

1. `func` 是作為函式參數傳入的函數指標。
2. 它必須指向接收 `double, double, int` 三個參數，並回傳 `double` 的函式。
3. `calculate(1000, 0.05, 2, compoundDiscount)` 表示用 `compoundDiscount` 規則，將 1000 元以 5% 利率折現 2 期。結果約為 `907.0294785`。
4. `calculate()` 沒有把折現公式寫死，因此可以傳入其他具有相同型別的折現函式，例如單利折現或其他定價規則，彈性較高。

---

## F3. 函數指標作為策略選擇

1. `payoffFunc` 的型別是：

```cpp
double (*payoffFunc)(double, double)
```

它指向接收 `spot`、`strike` 兩個 `double`，並回傳 `double` 的函式。

2. Forward payoff 為 `spot - strike`，可能是負值。Call payoff 為 `max(spot - strike, 0.0)`，最低為 0。
3. `payoff(120, 100, callPayoff)` 的結果是 `20`。
4. `payoff(80, 100, callPayoff)` 的結果是 `0`。
5. 這與策略模式相似，因為主要函式 `payoff()` 提供固定介面，而實際計算規則由呼叫端傳入。更換函式就能更換策略，不必修改 `payoff()` 本身。

---

## F4. 函數指標與二分法

1. `func` 是函數指標，指向二分法要尋找根的目標函式。它接收一個 `double` 並回傳 `double`。
2. `bisection()` 不直接寫死 `x * x - 2.0`，是為了讓同一個二分法程式能處理不同目標函式。
3. `bisection(0, 2, f)` 尋找 `x * x - 2 = 0` 在 `[0, 2]` 之間的根，也就是近似求 `sqrt(2)`，結果約為 `1.4142135624`。
4. 若要計算 YTM，`func(y)` 可以表示「使用殖利率 `y` 算出的債券價格減去市場價格」。二分法尋找 `func(y) = 0` 的 `y`。
5. 數值演算法與特定金融公式被分離。只要傳入型別相容的函式，同一個二分法便可處理不同問題，因此更泛用。

---

## F5. 函數指標陣列

```cpp
double (*ops[3])(double, double) = {add, subtract, multiply};
```

1. `ops` 是包含三個函數指標的陣列。每個指標都指向接收兩個 `double` 並回傳 `double` 的函式。
2. `ops[0]` 指向 `add`。
3. 三行輸出依序為 `5`、`1`、`6`。
4. 金融計算器可以讓不同索引對應不同功能，例如加總現金流、計算差額、計算部位價值，或選擇不同定價公式。
5. 函數指標語法較複雜，而且 `ops[0]` 這類數字索引無法直接表達功能名稱。索引順序錯誤也可能呼叫錯誤函式，因此可讀性與維護性較差。

---

## F6. 函數指標與 lambda 的限制

```cpp
double rate = 0.05;
auto df = [rate](int t) {
    return 1.0 / pow(1.0 + rate, t);
};
```

1. 此 lambda 捕捉外部變數 `rate`，而且是 capture by value。
2. 它不能直接轉換成一般函數指標。
3. 有 capture 的 lambda 物件需要保存被捕捉的狀態，例如 `rate` 的副本；一般函數指標只保存函式位址，沒有空間保存額外狀態，因此兩者不能直接互換。
4. 沒有 capture 的 lambda 可以轉換為型別相容的函數指標，例如：

```cpp
auto square = [](double x) { return x * x; };
double (*fp)(double) = square;
```

5. Lambda 是編譯器產生的函式物件，可以具有自己的資料狀態；函數指標只是函式位址，功能較簡單。

---

## F7. 使用 using 簡化函數指標

1. 將 `Function` 定義為型別別名，代表「指向接收一個 `double` 並回傳 `double` 的函式之指標」。
2. 第二種寫法較容易閱讀：

```cpp
double calculate(double x, Function func);
```

3. 複雜函數指標有很多括號、星號及參數型別，容易閱讀或撰寫錯誤。`using` 可以替整個型別取一個有意義的名稱。
4. 在大型程式中，型別別名能統一 callback 介面、減少重複語法，並讓未來修改函式型別時只需調整一個位置。

---

## F8. 函數指標的空指標風險

```cpp
double (*fp)(double) = nullptr;
cout << fp(3.0) << endl;
```

1. `fp` 目前沒有指向任何函式，其值為 `nullptr`。
2. 呼叫空函數指標會造成未定義行為，程式通常可能直接當掉。
3. 呼叫前檢查可以確認指標中存在有效函式位址，避免跳到不存在的程式位置。
4. 較安全的寫法：

```cpp
if (fp != nullptr) {
    cout << fp(3.0) << endl;
} else {
    cout << "Function pointer is null" << endl;
}
```
