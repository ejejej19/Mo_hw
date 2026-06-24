# C. 函式設計、函式重載與傳遞方式

> 本部分共 8 題，題目要求任選 3 題作答。以下整理 C1 到 C8 的完整中文答案。

---

## C1. Function overloading 基本概念

函式重載是指在同一個作用域中，定義多個名稱相同、但參數列表不同的函式。參數列表的差異可以是參數數量不同、參數型別不同，或型別排列順序不同。

```cpp
double presentValue(double cashflow, double rate, int period);
double presentValue(double cashflow, double rate, double time);
double presentValue(double cashflow, double rate);
```

這三個函式構成合法重載：

1. 第一個函式的第三個參數是 `int`。
2. 第二個函式的第三個參數是 `double`。
3. 第三個函式只有兩個參數。

編譯器會根據呼叫時提供的參數數量與型別，選擇最適合的版本。

---

## C2. 回傳型別不能單獨形成重載

```cpp
double discountFactor(double rate, int period);
int discountFactor(double rate, int period);
```

1. 這不是合法的函式重載，兩個函式不能同時存在。
2. 兩個函式的名稱與參數列表完全相同，只有回傳型別不同。C++ 不允許只依靠回傳型別形成重載。
3. C++ 編譯器會根據函式名稱以及呼叫時的引數來判斷版本，不會根據接收回傳值的變數型別來選擇函式。因此只改變回傳型別會造成無法區分的情況。

---

## C3. 函式重載與金融語意

可以設計以下三個 `presentValue()` 函式：

```cpp
double presentValue(double cashflow, double rate);
double presentValue(double cashflow, double rate, int periods);
double presentValue(double cashflow, double rate, double time);
```

1. 第一個版本適用於將單一現金流折現一期。
2. 第二個版本適用於固定金額、固定整數期數的多期現金流。
3. 第三個版本適用於單一現金流，且折現時間可以包含非整數期間，例如 `1.5` 年。

這些版本可由參數數量，以及第三個參數是 `int` 或 `double` 來區分。

---

## C4. Overload resolution

```cpp
void printRate(int r) {
    cout << "int" << endl;
}

void printRate(double r) {
    cout << "double" << endl;
}
```

各呼叫結果：

```cpp
printRate(5);          // int
printRate(5.0);        // double
printRate(5 / 100);    // int
printRate(5.0 / 100);  // double
```

1. 四行依序輸出 `int`、`double`、`int`、`double`。
2. `5` 是 `int`，`5.0` 是 `double`。`5 / 100` 先進行整數除法，結果為整數 `0`；`5.0 / 100` 進行浮點數除法，結果為 `double` 型別的 `0.05`。
3. 整數除法不只會影響數值結果，也會影響重載解析，使編譯器選擇 `int` 版本。

---

## C5. Ambiguous overload

```cpp
void f(long x);
void f(double x);

f(10);
```

1. 此呼叫會產生重載解析問題。
2. `10` 的型別是 `int`。從 `int` 轉換成 `long` 和從 `int` 轉換成 `double` 都屬於標準轉換，而且沒有任何一個版本明顯優於另一個，因此編譯器會判定呼叫具有歧義並產生編譯錯誤。
3. 如果多個重載的語意和可接受型別過於接近，使用者可能遇到模糊呼叫。可以使用明確型別，例如 `f(10L)` 或 `f(10.0)`，但更好的方式是重新設計介面，使不同版本的用途更清楚。

---

## C6. Default argument 與 function overloading

```cpp
double bondPrice(double face, double couponRate, int years, int freq = 2);
double bondPrice(double face, double couponRate, int years);
```

1. 第一個函式因為 `freq` 有預設值，所以可以用三個參數呼叫；第二個函式也接受三個參數，兩者的可呼叫形式重疊。
2. 呼叫 `bondPrice(100000, 0.03, 5)` 時，兩個函式都符合，因此編譯器無法選擇，會產生 ambiguous call 編譯錯誤。
3. 解決方法可以是只保留具有預設參數的版本：

```cpp
double bondPrice(double face, double couponRate, int years, int freq = 2);
```

另一種方式是移除預設值，保留兩個參數數量明確不同的重載版本。

```cpp
double bondPrice(double face, double couponRate, int years, int freq);
```

---

## C7. 回傳值與輸出參數

設計一：

```cpp
double bondPrice(double face, double couponRate, int years, int freq, double y);
```

設計二：

```cpp
void bondPrice(double face, double couponRate, int years,
               int freq, double y, double& price);
```

1. 第一種通常較容易閱讀，呼叫者可以直接看到函式會產生債券價格。
2. 第二種使用 `double& price` 作為 output parameter。
3. 如果只需要回傳一個結果，第一種直接回傳 `double` 的設計通常較佳。
4. 如果需要同時回傳 `price`、`duration` 和 `convexity`，可以定義一個 `struct`：

```cpp
struct BondResult {
    double price;
    double duration;
    double convexity;
};

BondResult analyzeBond(...);
```

也可以使用三個 reference output parameters，但 `struct` 通常更清楚且較容易擴充。

---

## C8. 函式副作用

```cpp
void normalizeRate(double& rate) {
    rate = rate / 100.0;
}
```

1. 此函式會修改呼叫端的資料，因為 `rate` 是 non-const reference。
2. 函式除了產生回傳值以外，還修改外部可觀察狀態，稱為副作用（side effect）。
3. 優點是可以直接更新呼叫端變數，不需要另外接收與指定回傳值。
4. 風險是呼叫端的資料可能在不明顯的情況下被修改，使程式較難閱讀、測試及除錯。在金融計算中，如果利率被重複標準化，也可能造成嚴重的計算錯誤。
