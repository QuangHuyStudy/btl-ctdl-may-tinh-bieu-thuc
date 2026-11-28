# BÁO CÁO BÀI TẬP LỚN CẤU TRÚC DỮ LIỆU & GIẢI THUẬT
## ĐỀ TÀI 8: MÁY TÍNH BIỂU THỨC
### PHẦN ĐÓNG GÓP CỦA THÀNH VIÊN 2: BỘ TÁCH TỪ (TOKENIZER) VÀ KIỂM TRA CÚ PHÁP (SYNTAX CHECKER)

Các tệp thuộc phần này (thư mục `core/tv2_tokenizer`): `token.h`, `token.cpp`, `tokenizer.h`, `tokenizer.cpp`, `syntax_checker.h`, `syntax_checker.cpp`.

---

## 1. PHÂN TÍCH VÀ THIẾT KẾ

### 1.1. Mô hình hóa bài toán

Đầu vào của chương trình là một chuỗi ký tự tự do do người dùng nhập, ví dụ `3.14 * r^2 + (-5) * sin(x)`. Chương trình không thể xử lý trực tiếp chuỗi thô vì:

1. Toán hạng có thể dài nhiều ký tự (số thực, tên biến, tên hàm).
2. Chuỗi có thể chứa khoảng trắng tùy ý, ký tự lạ hoặc lỗi cú pháp (sai ngoặc, thiếu toán hạng, ...).
3. Dấu `-` có hai nghĩa: phép trừ hai ngôi và phép đổi dấu một ngôi.

**Nhiệm vụ của Thành viên 2:**

- **Phân tích từ vựng (`tokenize`):** chuyển chuỗi thô thành danh sách các token, phân loại số thực, biến, hàm, toán tử, dấu ngoặc, đồng thời gắn cờ cho dấu `-` một ngôi.
- **Kiểm tra cú pháp (`checkSyntax`):** kiểm tra ngoặc cân bằng và thứ tự các token hợp lệ, báo lỗi kèm vị trí ký tự (chỉ số tính từ 0).
- **Cung cấp cấu trúc dữ liệu dùng chung (`Token`, `TokenList`):** TV1 dùng để chuyển trung tố sang hậu tố/tiền tố và tính giá trị, TV3 dùng để dựng cây biểu thức. Tệp `token.h` là hợp đồng chung của cả nhóm.

### 1.2. Đặc tả dữ liệu vào / ra

**Dữ liệu vào:** một chuỗi `std::string` biểu thức. Các thành phần được hỗ trợ:

| Thành phần | Quy tắc nhận dạng | Ví dụ |
| :--- | :--- | :--- |
| Số thực | Chữ số, hoặc dấu `.` theo sau là chữ số; tối đa một dấu `.` | `123`, `3.14159`, `0.5`, `.25` |
| Biến | `[a-zA-Z_][a-zA-Z0-9_]*`, phân biệt hoa thường | `x`, `count`, `ans`, `sigma` |
| Hàm | `sin`, `cos`, `tan`, `cot`, `sqrt`, `abs`, `ln`, `log`, `exp` (không phân biệt hoa thường, được chuyển về chữ thường) | `sin(x)`, `SQRT(4)` |
| Toán tử | `+`, `-`, `*`, `/`, `%`, `^` | `a % b` |
| Âm một ngôi | `-` ở vị trí một ngôi | `-5`, `2 * -3` |
| Ngoặc | `(`, `)` | `(a + b)` |

Dấu `+` một ngôi (đầu biểu thức, sau toán tử, sau `(`) được bỏ qua, không tạo token, vì không làm đổi giá trị. Khoảng trắng được bỏ qua. Dấu phẩy, ký hiệu khoa học (`1e5`) và các ký tự khác không được hỗ trợ.

**Dữ liệu ra:**

- Hàm `bool tokenize(const std::string& s, TokenList& out, int& errPos, std::string& errMsg)`: trả `true` và điền `out` nếu thành công; trả `false` kèm `errPos` (vị trí lỗi) và `errMsg` (mô tả) nếu có lỗi từ vựng. Khi lỗi, hàm tự giải phóng `out`.
- Hàm `bool checkSyntax(const TokenList& tokens, int& errPos, std::string& errMsg)`: trả `true` nếu hợp lệ; ngược lại trả `false` kèm `errPos`, `errMsg`. Người gọi chịu trách nhiệm `tlDestroy` danh sách token.

### 1.3. Cấu trúc dữ liệu và lý do lựa chọn

```cpp
enum TokenType {
    TOK_NUMBER,    // số thực
    TOK_VARIABLE,  // tên biến
    TOK_OPERATOR,  // + - * / % ^
    TOK_FUNCTION,  // sin, cos, tan, cot, sqrt, abs, ln, log, exp
    TOK_LPAREN,    // (
    TOK_RPAREN     // )
};

struct Token {
    TokenType type;
    double value;       // dùng khi type == TOK_NUMBER
    std::string text;   // tên biến/hàm hoặc ký hiệu toán tử
    int position;       // vị trí trong chuỗi gốc (để báo lỗi)
    bool unary;         // true nếu là dấu âm một ngôi
};

struct TokenList {      // mảng động tự cài đặt
    Token* items;
    int size;
    int capacity;
};

void tlInit(TokenList& l);                    // capacity = 8, size = 0
void tlAppend(TokenList& l, const Token& t);  // thêm cuối, tự nhân đôi capacity
void tlDestroy(TokenList& l);                 // delete[] và đặt về 0
```

Dấu `-` một ngôi không có kiểu token riêng: nó vẫn là `TOK_OPERATOR` với `text = "-"`, chỉ khác ở cờ `unary = true`. Các module sau nhận biết bằng điều kiện `t.type == TOK_OPERATOR && t.unary`.

**So sánh các phương án lưu danh sách token:**

| Tiêu chí | Mảng động tự cài (`TokenList`), **được chọn** | Danh sách liên kết đơn | `std::vector` |
| :--- | :--- | :--- | :--- |
| Quy định môn học | Hợp lệ (tự cài, không dùng STL) | Hợp lệ | Không được dùng ở phần lõi |
| Thêm cuối | O(1) khấu hao (nhân đôi khi đầy) | O(1) nếu giữ con trỏ `tail` | O(1) khấu hao |
| Truy cập theo chỉ số | O(1) | O(n) | O(1) |
| Phù hợp với các module sau | TV1 và TV3 duyệt bằng `items[i]`; TV1 chèn phần tử khi tạo tiền tố bằng cách dịch các phần tử trong mảng | Phải sửa lại code TV1, TV3 | Không được phép |
| Bộ nhớ | Một khối liên tục, tối đa gấp đôi số token | Thêm một con trỏ cho mỗi nút | Tương tự mảng động |
| Giải phóng | Một lệnh `delete[]` | Phải duyệt xóa từng nút | Tự động |

**Kết luận:** chọn mảng động vì cả TV1 và TV3 đều truy cập token theo chỉ số, và mảng cho phép duyệt tuần tự cũng như truy cập ngẫu nhiên với chi phí thấp. Việc nhân đôi `capacity` khi đầy bảo đảm tổng chi phí sao chép qua n lần thêm không quá khoảng 2n, nên `tlAppend` là O(1) khấu hao.

### 1.4. Sơ đồ tương tác giữa các module

```
[Người dùng nhập chuỗi biểu thức]
              │
              ▼
┌──────────────────────────────────────────────┐
│ MODULE TV2                                   │
│  1. tokenize: tách số, biến, hàm, toán tử,   │
│     ngoặc; gắn cờ unary cho dấu '-'          │
│  2. checkSyntax: ngoặc cân bằng, token đầu / │
│     cuối, từng cặp token kề nhau             │
└──────────────────────┬───────────────────────┘
                       ▼ TokenList hợp lệ
┌──────────────────────────────────────────────┐
│ MODULE TV1: infixToPostfix / infixToPrefix   │
│ (Shunting-yard, ngăn xếp), evalPostfix       │
│  - tra giá trị biến trong bảng băm của TV4   │
└──────────────────────┬───────────────────────┘
                       ▼ biểu thức hậu tố
┌──────────────────────────────────────────────┐
│ MODULE TV3: buildTree, duyệt NLR / LNR / LRN │
└──────────────────────────────────────────────┘
```

Luồng này được cài đặt trong hàm `processExpression` của `core/tv1_stack_converter/main.cpp`.

---

## 2. THUẬT TOÁN VÀ ĐÁNH GIÁ ĐỘ PHỨC TẠP

### 2.1. Thuật toán `tokenize`

Hàm duyệt chuỗi một lần bằng chỉ số `i`. Mỗi vòng lặp xử lý một trường hợp, theo thứ tự:

1. **Khoảng trắng:** bỏ qua.
2. **Số:** bắt đầu bằng chữ số, hoặc `.` mà ký tự kế tiếp là chữ số. Đọc liên tục chữ số và dấu `.`, đếm số dấu `.`; nếu vượt quá 1 thì báo lỗi tại vị trí dấu `.` thứ hai. Đổi sang `double` bằng `std::stod`.
3. **Dấu `.` đứng riêng:** báo lỗi "Dấu chấm không hợp lệ".
4. **Định danh:** bắt đầu bằng chữ cái hoặc `_`, tiếp tục bằng chữ, số, `_`. Nếu tên (không phân biệt hoa thường) thuộc danh sách hàm thì tạo `TOK_FUNCTION` và đổi `text` về chữ thường; ngược lại tạo `TOK_VARIABLE`.
5. **Ngoặc:** tạo `TOK_LPAREN` hoặc `TOK_RPAREN`.
6. **Dấu `-`:** xem mục 2.2.
7. **Các toán tử `+ * / % ^`:** tạo `TOK_OPERATOR` với `unary = false`. Riêng `+` ở vị trí một ngôi thì bị bỏ qua.
8. **Ký tự khác:** báo lỗi "Ký tự không hợp lệ" kèm vị trí.

Cuối cùng, nếu không có token nào thì báo "Biểu thức rỗng" tại vị trí 0. Mọi nhánh lỗi đều gọi `tlDestroy(out)` trước khi trả `false`.

### 2.2. Phân biệt dấu `-` một ngôi và hai ngôi

Dấu `-` là **một ngôi** (`unary = true`) khi và chỉ khi:

1. Nó là token đầu tiên của biểu thức, hoặc
2. Token liền trước nó là một toán tử (`TOK_OPERATOR`, kể cả một ngôi) hoặc dấu ngoặc mở (`TOK_LPAREN`).

Ngược lại (token liền trước là số, biến hoặc `)`) thì là **hai ngôi**. Nếu token liền trước là hàm (ví dụ `sin -x`), dấu `-` được xem là hai ngôi và lỗi sẽ do `checkSyntax` bắt vì hàm phải theo sau bởi `(`.

Ví dụ:

| Biểu thức | Token (`u` = một ngôi) |
| :--- | :--- |
| `-5 + 3` | `-(u) 5 + 3` |
| `10 * -3 + 4 / -2` | `10 * -(u) 3 + 4 / -(u) 2` |
| `5 - -3` | `5 -(hai ngôi) -(u) 3` |
| `(-x + 5) * -(y + 2)` | `( -(u) x + 5 ) * -(u) ( y + 2 )` |

Cờ `unary` là điều kiện để TV1 áp đúng độ ưu tiên (một ngôi = 3, kết hợp phải; `^` = 4; `* / %` = 2; `+ -` = 1). Do đó `-2 ^ 2` cho kết quả `-4`.

### 2.3. Thuật toán `checkSyntax`

Hàm chạy ba giai đoạn theo thứ tự và dừng ở lỗi đầu tiên gặp phải.

**Giai đoạn 1: ngoặc cân bằng.** Dùng một ngăn xếp số nguyên (mảng `int` cấp phát `n + 1` phần tử, đủ vì số `(` không thể vượt quá số token) để lưu `position` của mọi dấu `(`. Gặp `)` mà ngăn xếp rỗng thì báo thừa `)` tại vị trí của nó. Duyệt xong mà ngăn xếp còn phần tử thì báo thiếu `)`, vị trí là của `(` đang ở đỉnh ngăn xếp. Dùng ngăn xếp thay vì biến đếm để biết chính xác `(` nào chưa được đóng.

**Giai đoạn 2: kiểm tra biên.**
- Token đầu không được là toán tử hai ngôi.
- Token cuối không được là toán tử (kể cả một ngôi) hoặc tên hàm.

**Giai đoạn 3: kiểm tra từng cặp token kề nhau (T1, T2), theo đúng thứ tự trong code:**

| Điều kiện | Ví dụ | Thông báo |
| :--- | :--- | :--- |
| T1 là `(`, T2 là `)` | `3 + () * 5` | Cặp ngoặc rỗng |
| T1 là toán tử, T2 là toán tử hai ngôi | `5 + * 3` | Hai toán tử hai ngôi liền nhau |
| T1 là toán tử, T2 là `)` | `( 5 + )` | Toán tử thiếu toán hạng phải |
| T1 và T2 đều là dấu âm một ngôi | `--5` | Hai dấu âm một ngôi liền nhau |
| T1 là hàm, T2 không phải `(` | `sin 5 + 2` | Hàm phải theo sau bởi `(` |
| T1 là `(`, T2 là toán tử hai ngôi | `( * 5 + 3 )` | Toán tử hai ngôi ngay sau `(` |
| T1 là số / biến / `)`, T2 là số / biến / hàm / `(` | `5 x`, `2(3)` | Hai toán hạng liền nhau (thiếu toán tử) |

Phép nhân ngầm (`2x`, `2(3)`) không được hỗ trợ: người dùng phải viết rõ toán tử `*`.

Checker không kiểm tra biến đã được gán giá trị hay chưa, không kiểm tra chia cho 0 (hai việc này thuộc bước tính giá trị của TV1).

### 2.4. Đánh giá độ phức tạp

| Thao tác | Thời gian | Bộ nhớ thêm |
| :--- | :--- | :--- |
| `tokenize` (N ký tự) | O(N): mỗi ký tự được duyệt đúng một lần | O(M), M là số token, M ≤ N |
| `tlAppend` | O(1) khấu hao | Dung lượng tối đa gấp đôi số token |
| `checkSyntax` (M token) | O(M): các lượt duyệt tuần tự | O(M) cho mảng ngăn xếp |
| **Toàn bộ TV2** | **O(N)** | **O(N)** |

---

## 3. KIỂM THỬ

Toàn bộ test dưới đây đã được biên dịch và chạy trên code thật (`g++ -std=c++17`). Cột "Bước bắt lỗi" cho biết lỗi do `tokenize` hay `checkSyntax` phát hiện.

### 3.1. Bảng test chính

| STT | Phân loại | Biểu thức | Kết quả | Vị trí lỗi | Bước bắt lỗi | Mô tả |
| :---: | :--- | :--- | :--- | :---: | :---: | :--- |
| 1 | Bình thường | `3 + 5 * 2 - 8 / 4` | Hợp lệ | - | - | 9 token |
| 2 | Bình thường | `3.14159 * r^2 + 0.5 * a * t^2` | Hợp lệ | - | - | 13 token, nhận đúng số thực và `^` |
| 3 | Bình thường | `sin(x) + cos(2 * y) - sqrt(abs(z - 10))` | Hợp lệ | - | - | Hàm và ngoặc lồng nhau |
| 4 | Bình thường | `-5 + 3` | Hợp lệ | - | - | `-` đầu là một ngôi |
| 5 | Bình thường | `10 * -3 + 4 / -2` | Hợp lệ | - | - | Hai dấu `-` một ngôi |
| 6 | Bình thường | `(-x + 5) * -(y + 2)` | Hợp lệ | - | - | Một ngôi sau `(` và sau `*` |
| 7 | Bình thường | `exp(-0.5 * ((x - mu) / sigma)^2)` | Hợp lệ | - | - | Dạng phân phối chuẩn |
| 8 | Biên | `42.0` | Hợp lệ | - | - | Chỉ một số |
| 9 | Biên | `ans` | Hợp lệ | - | - | Chỉ một biến |
| 10 | Biên | `   3   +    (  5   *  x )   ` | Hợp lệ | - | - | Khoảng trắng bất thường |
| 11 | Biên | `-(-(-x))` | Hợp lệ | - | - | Ba dấu `-` một ngôi, có ngoặc ngăn cách |
| 12 | Sai | (chuỗi toàn khoảng trắng) | Lỗi | 0 | tokenize | Biểu thức rỗng |
| 13 | Sai | `3 + 5 @ 2` | Lỗi | 6 | tokenize | Ký tự `@` không hợp lệ |
| 14 | Sai | `x * $y` | Lỗi | 4 | tokenize | Ký tự `$` không hợp lệ |
| 15 | Sai | `3.14.15 + 2` | Lỗi | 4 | tokenize | Số có hai dấu chấm |
| 16 | Sai | `5 + . - 2` | Lỗi | 4 | tokenize | Dấu chấm đứng riêng |
| 17 | Sai | `((x + 1) * 2` | Lỗi | 0 | checkSyntax | Thiếu `)` cho `(` đầu |
| 18 | Sai | `(x + 1)) * 2` | Lỗi | 7 | checkSyntax | Thừa `)` |
| 19 | Sai | `3 + () * 5` | Lỗi | 5 | checkSyntax | Ngoặc rỗng |
| 20 | Sai | `* 5 + 3` | Lỗi | 0 | checkSyntax | Bắt đầu bằng toán tử hai ngôi |
| 21 | Sai | `5 + 3 -` | Lỗi | 6 | checkSyntax | Thiếu toán hạng ở cuối |
| 22 | Sai | `5 + * 3` | Lỗi | 4 | checkSyntax | `+` và `*` liền nhau |
| 23 | Sai | `( * 5 + 3 )` | Lỗi | 2 | checkSyntax | Toán tử hai ngôi sau `(` |
| 24 | Sai | `( 5 + )` | Lỗi | 4 | checkSyntax | `+` thiếu toán hạng phải |
| 25 | Sai | `sin 5 + 2` | Lỗi | 4 | checkSyntax | Hàm `sin` thiếu `(` |
| 26 | Sai | `5 x + 3 y` | Lỗi | 2 | checkSyntax | Thiếu toán tử giữa `5` và `x` |
| 27 | Sai | `--5` | Lỗi | 1 | checkSyntax | Hai dấu âm một ngôi liền nhau |

### 3.2. Các trường hợp biên bổ sung

| Biểu thức | Kết quả | Nhận xét |
| :--- | :--- | :--- |
| `+5` | Hợp lệ, chỉ còn token `5` | `+` một ngôi bị bỏ qua |
| `3 + +4` | Hợp lệ (như `3 + 4`) | Khác với `--5` bị lỗi |
| `2 ^ -3` | Hợp lệ | `-` sau toán tử là một ngôi |
| `SIN(x)` | Hợp lệ, `text` thành `sin` | Tên hàm không phân biệt hoa thường |
| `max(1,2)` | Lỗi tokenize, vị trí 5 | Không hỗ trợ dấu phẩy |
| `cbrt(8)` | Lỗi checkSyntax, vị trí 4 | `cbrt` không thuộc danh sách hàm nên được xem là biến |
| `sin()` | Lỗi checkSyntax, vị trí 4 | Ngoặc rỗng |
| `2(3)`, `(3)(4)`, `2x` | Lỗi checkSyntax | Không có phép nhân ngầm |
| `1e5` | Lỗi checkSyntax, vị trí 1 | Không hỗ trợ ký hiệu khoa học |
| Số 400 chữ số `9` | `std::stod` ném ngoại lệ, chương trình dừng | Xem mục 4 |

### 3.3. Kiểm thử tích hợp

| Biểu thức nhập | Hậu tố | Tiền tố | Kết quả |
| :--- | :--- | :--- | :--- |
| `3 + 4 * (x - 2)` (chưa gán `x`) | `3 4 x 2 - * +` | `+ 3 * 4 - x 2` | Báo "biến `x` chưa được gán giá trị"; cây 7 nút, cao 4 |
| `-2 ^ 2 + sin(0)` | `2 2 ^ neg 0 sin +` | `+ neg ^ 2 2 sin 0` | `-4` |

---

## 4. HẠN CHẾ VÀ HƯỚNG PHÁT TRIỂN

1. **Số quá lớn:** khi số vượt khoảng `1e308`, `std::stod` ném ngoại lệ `out_of_range` mà `tokenize` chưa bắt, làm chương trình dừng đột ngột. Hướng khắc phục: bọc `std::stod` bằng `try/catch` và báo lỗi tại vị trí bắt đầu của số.
2. **Hàm và ký hiệu chưa hỗ trợ:** chưa có dấu phẩy (hàm nhiều tham số), các hàm `cbrt`, `ceil`, `floor`, `round`, và ký hiệu khoa học (`1e5`). Muốn bổ sung cần sửa đồng bộ tokenizer, checker, bộ chuyển đổi của TV1 và bộ tính giá trị/cây của TV3.
3. **Báo lỗi:** `checkSyntax` chỉ báo lỗi đầu tiên theo thứ tự (ngoặc, biên, cặp kề) chứ không liệt kê mọi lỗi. Một biểu thức sai nhiều chỗ sẽ báo lỗi ngoặc trước dù lỗi khác nằm bên trái hơn. Chương trình chưa vẽ dấu `^` chỉ vị trí lỗi dưới chuỗi biểu thức, chỉ in số vị trí.
4. **Dấu `+` một ngôi** bị bỏ qua, trong khi hai dấu `-` một ngôi liền nhau bị coi là lỗi. Đây là hành vi có chủ ý của code hiện tại.
5. **Quản lý bộ nhớ:** `tokenize` tự gọi `tlInit(out)`, nên người gọi phải truyền vào `TokenList` chưa chứa dữ liệu (như `TokenList tokens{}` trong `main.cpp`). Khi `checkSyntax` báo lỗi, người gọi phải tự gọi `tlDestroy`.
