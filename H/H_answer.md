# H. 小型金融計算程式實作

## 程式內容

程式檔案：`H.cpp`

要求輸入學號，並計算：

- `S`：學號最後三碼
- `L`：學號最後一碼
- `D`：學號所有數字的總和

依題目規則產生面額、票面利率、到期年數、付息頻率與 YTM，並逐期輸出現金流、現值及債券價格。

---

## 參數產生方式

```text
face       = 100000 + S * 10
couponRate = 0.02 + L * 0.002
years      = 2 + (L % 4)
ytm        = 0.015 + D * 0.001
```

付息頻率：

```text
若 L % 3 == 0，freq = 1
若 L % 3 == 1，freq = 2
若 L % 3 == 2，freq = 4
```

每期票息：

```text
coupon = face * couponRate / freq
```

每期殖利率：

```text
periodRate = ytm / freq
```

最後一期現金流包含票息與面額本金。

---

## H5. 程式說明問題

### 1. presentValue() 函式使用哪些參數？

```cpp
double presentValue(double cashflow, double rate, int period);
```

此函式使用三個參數：

- `cashflow`：該期現金流金額。
- `rate`：每一期的折現率。在本程式中傳入的是 `ytm / freq`。
- `period`：現金流發生的期數。

計算公式為：

```text
PV = cashflow / (1 + rate)^period
```

---

### 2. bondPrice() 函式是否修改傳入參數？

不會。`bondPrice()` 的參數使用 pass by value：

```cpp
double bondPrice(double face, double couponRate,
                 int years, int freq, double y);
```

函式收到的是各參數的副本。函式內即使修改副本，也不會改變 `main()` 中的原始變數。本程式實際上也沒有修改這些參數。

---

### 3. 程式哪一行處理最後一期本金？

在 `bondPrice()` 與輸出明細的迴圈中，都使用以下判斷：

```cpp
if (period == totalPeriods) {
    cashflow += face;
}
```

當目前期數等於最後一期時，程式將面額 `face` 加入最後一期票息，因此最後一期現金流為：

```text
coupon + face
```

---

### 4. 如果 freq 從 1 改成 2，程式哪些地方會受到影響？

以下項目會改變：

1. 總期數 `totalPeriods = years * freq` 會增加。
2. 每期票息 `coupon = face * couponRate / freq` 會減少。
3. 每期折現率 `periodRate = ytm / freq` 會減少。
4. 現金流發生次數會增加。
5. 每一期現值會改變。
6. 最後算出的債券價格也可能改變。

年票息總額原則上仍為：

```text
face * couponRate
```

但票息會分成更多期支付與折現。

---

### 5. 如果 ytm 上升，債券價格應該上升還是下降？程式是否符合此方向？

YTM 上升時，債券價格應該下降。

原因是現值公式的分母為：

```text
(1 + ytm / freq)^period
```

當 YTM 上升時，分母變大，因此每一期現金流的現值下降，所有現值加總後的債券價格也會下降。

本程式的 `presentValue()` 使用相同折現關係，因此提高 `ytm` 後，計算出的債券價格會下降，符合債券價格與殖利率反向變動的金融原理。

---

## 執行方式

開啟 `H.cpp` 後執行程式，依提示輸入自己的學號：

```text
Enter Student ID: 你的學號
```
