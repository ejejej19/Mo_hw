# B. 指標、參考與記憶體語意

> 本部分共 10 題，題目要求任選 4 題作答。以下整理 B1 到 B10 的完整中文答案，可依需要選擇其中 4 題放入正式作業。

---

## B1. 指標基本概念

題目程式：

```cpp
int x = 10;
int* p = &x;
cout << *p << endl;
```

1. `x` 是一個 `int` 型別的變數，值為 `10`。
2. `p` 是一個指向 `int` 的指標變數，裡面存放的是 `x` 的位址。
3. `&x` 是 `x` 的記憶體位址。
4. `*p` 是對指標 `p` 解參考，意思是取得 `p` 所指向位置中的值，也就是 `x` 的值。
5. 程式輸出為 `10`。

---

## B2. 指標修改原始變數

題目程式：

```cpp
void addOne(int* p) {
    *p = *p + 1;
}

int main() {
    int x = 10;
    addOne(&x);
    cout << x << endl;
}
```

1. 程式輸出為 `11`。
2. `addOne(&x)` 傳入的是 `x` 的記憶體位址。
3. 因為函式中的 `p` 指向 `main()` 裡的 `x`，所以 `*p = *p + 1` 會直接修改 `x` 本身。
4. 若函式參數改成 `int p`，則函式只會收到一份整數值的副本，修改 `p` 不會影響 `main()` 中的 `x`。

---

## B3. 指標與陣列

題目程式：

```cpp
double cashflows[3] = {100.0, 100.0, 1100.0};
cout << cashflows << endl;
cout << &cashflows[0] << endl;
cout << cashflows[1] << endl;
```

1. `cashflows` 在多數運算式中會代表陣列第一個元素的位址。
2. `&cashflows[0]` 也是第一個元素的位址。
3. `cashflows[1]` 的值是 `100.0`。
4. 陣列名稱在多數情況下會轉換成指向第一個元素的指標，但陣列本身不是一個可以任意改變指向位置的指標變數。

---

## B4. 指標運算與現金流加總

題目程式：

```cpp
double cashflows[3] = {100.0, 100.0, 1100.0};
double sum = 0.0;
for (int i = 0; i < 3; i++) {
    sum += *(cashflows + i);
}
cout << sum << endl;
```

1. `cashflows + i` 代表從陣列第一個元素開始，往後移動 `i` 個元素後的位址。
2. `*(cashflows + i)` 等價於 `cashflows[i]`。
3. 程式輸出為 `1300`。
4. `cashflows[i]` 是較容易閱讀的寫法，本質上與指標運算加上解參考有關。

---

## B5. 空指標風險

題目程式：

```cpp
int* p = nullptr;
cout << *p << endl;
```

1. `nullptr` 代表此指標目前沒有指向任何有效物件。
2. 上述程式嘗試解參考空指標，也就是使用 `*p` 取得不存在的物件。
3. 解參考空指標是危險的，因為會造成未定義行為，程式可能當掉，也可能產生不可預期結果。
4. 較安全的檢查方式：

```cpp
if (p != nullptr) {
    cout << *p << endl;
} else {
    cout << "p is nullptr" << endl;
}
```

---

## B6. Dangling pointer

題目程式：

```cpp
int* createValue() {
    int x = 100;
    return &x;
}
```

1. 嚴重問題是函式回傳了區域變數 `x` 的位址。
2. `x` 的生命週期在 `createValue()` 函式結束時就結束。
3. 回傳 `&x` 之後，該指標指向的記憶體不再有效。
4. 這種錯誤稱為 dangling pointer，也就是懸空指標。

---

## B7. Reference 基本概念

題目程式：

```cpp
int x = 10;
int& ref = x;
ref = 20;
cout << x << endl;
```

1. `ref` 是 `x` 的 reference，也就是 `x` 的另一個名稱。
2. `ref = 20` 會改變 `x`，因為 `ref` 和 `x` 代表同一個變數。
3. 程式輸出為 `20`。
4. Reference 通常必須綁定到既有物件，使用起來像原本的變數；pointer 則是存放位址的變數，可以重新指向其他物件，也可以是 `nullptr`。

---

## B8. Pass by reference

題目程式：

```cpp
void addOne(int& x) {
    x = x + 1;
}

int main() {
    int a = 10;
    addOne(a);
    cout << a << endl;
}
```

1. 程式輸出為 `11`。
2. 因為 `addOne()` 的參數 `x` 是 reference，呼叫時會成為 `a` 的另一個名稱，所以函式可以修改 `a`。
3. 與 `void addOne(int* p)` 相比，reference 寫法呼叫時不用寫 `&a`，函式內也不用寫 `*p`，語法較簡潔。不過 pointer 可以是 `nullptr`，reference 通常代表一定有有效物件。
4. 當參數必須存在、不應該是空值，而且希望語法簡潔時，會偏好使用 reference。

---

## B9. Pass by value vs pass by reference

題目程式：

```cpp
void f1(double x) {
    x = x + 1.0;
}

void f2(double& x) {
    x = x + 1.0;
}

double rate = 0.05;
f1(rate);
cout << rate << endl;
f2(rate);
cout << rate << endl;
```

1. 第一次輸出為 `0.05`。
2. 第二次輸出為 `1.05`。
3. `f1` 是 pass by value，函式收到的是 `rate` 的副本，所以修改 `x` 不會改到原本的 `rate`。`f2` 是 pass by reference，`x` 代表原本的 `rate`，所以會修改呼叫端的變數。
4. 在金融計算中，如果某個值只是輸入參數，例如利率、價格、現金流金額，而函式不應該改變它，就不應使用 non-const reference，避免函式產生不必要的副作用。

---

## B10. const reference

函式設計：

```cpp
double calculatePrice(const double& rate);
```

1. 使用 `const` 是為了保證函式內不能修改 `rate`，讓輸入參數受到保護。
2. 使用 `&` 是 pass by reference，可避免複製參數。對 `double` 這種小型型別效益不大，但對大型物件很有意義。
3. 此函式不能修改 `rate`，因為參數型別是 `const double&`。
4. 在大型程式或大型資料物件中，`const reference` 可以避免不必要的複製，提高效率，同時保證函式不會意外修改輸入資料。
