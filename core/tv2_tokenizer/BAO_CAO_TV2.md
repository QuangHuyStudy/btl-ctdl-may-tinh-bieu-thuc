# BÁO CÁO BÀI TẬP LỚN CẤU TRÚC DỮ LIỆU & GIẢI THUẬT
## ĐỀ TÀI 8: MÁY TÍNH BIỂU THỨC VÀ CÂY BIỂU THỨC
### PHẦN ĐÓNG GÓP CỦA THÀNH VIÊN 2: BỘ TÁCH TỪ (TOKENIZER) VÀ KIỂM TRA CÚ PHÁP (SYNTAX CHECKER)

---

## 1. PHÂN TÍCH VÀ THIẾT KẾ (CHO MODULE CỦA THÀNH VIÊN 2)

### 1.1. Mô hình hóa bài toán
Trong bài toán tính giá trị và xây dựng cây biểu thức, đầu vào là một chuỗi ký tự tự do do người dùng nhập từ bàn phím (ví dụ: `3.14 * r^2 + (-5) * sin(x)`). Máy tính không thể xử lý trực tiếp chuỗi ký tự thô vì:
1. Các toán hạng có thể có độ dài nhiều ký tự (số thực nhiều chữ số, tên biến, tên hàm).
2. Chuỗi có thể chứa khoảng trắng bất kỳ, ký tự lạ hoặc lỗi cú pháp (sai ngoặc, thiếu toán hạng, v.v.).
3. Dấu trừ `-` mang hai ngữ nghĩa khác nhau hoàn toàn: phép trừ hai ngôi (binary subtraction) và phép đổi dấu một ngôi (unary negation).

**Nhiệm vụ của Thành viên 2:**
- **Phân tích từ vựng (Lexical Analysis / Tokenizer):** Chuyển đổi dòng ký tự thô thành một chuỗi các đơn vị từ vựng có nghĩa (**Token**), phân loại chính xác kiểu dữ liệu (số thực, biến, hàm, toán tử, dấu ngoặc).
- **Phân tích cú pháp (Syntax Checking):** Kiểm tra tính hợp lệ của biểu thức theo văn phạm toán học chuẩn (Backus-Naur Form giản lược), phát hiện chính xác vị trí lỗi (cột/index) và đưa ra thông báo lỗi trực quan.
- **Cung cấp cấu trúc nền tảng (`Token` và `TokenList`):** Đóng vai trò là xương sống dữ liệu cho toàn bộ nhóm (TV1 dùng để chuyển Shunting-yard, TV3 dùng để dựng cây biểu thức, TV4 dùng để nạp tệp và thực nghiệm).

---

### 1.2. Đặc tả dữ liệu Vào / Ra (Input / Output Specification)

- **Dữ liệu vào (Input):**
  - Một chuỗi văn bản `std::string expression` do người dùng nhập hoặc đọc từ tệp.
  - Hỗ trợ các thành phần:
    + Số thực: `123`, `3.14159`, `0.5`, `.25`.
    + Biến: `x`, `y`, `count`, `ans`, `mu`, `sigma`,... (`[a-zA-Z_][a-zA-Z0-9_]*`).
    + Hàm toán học: `sin`, `cos`, `tan`, `cot`, `sqrt`, `cbrt`, `abs`, `ln`, `log`, `exp`, `ceil`, `floor`, `round`.
    + Toán tử hai ngôi: `+`, `-`, `*`, `/`, `%`, `^`.
    + Toán tử một ngôi: `-` (đổi dấu).
    + Dấu bao đóng và phân cách: `(`, `)`, `,`.

- **Dữ liệu ra (Output):**
  - **Trường hợp hợp lệ:** Đối tượng `TokenList` chứa danh sách liên kết các `Token` theo đúng thứ tự xuất hiện, trong đó dấu `-` đã được gắn cờ chuẩn xác (`OPERATOR` hoặc `UNARY_MINUS`).
  - **Trường hợp không hợp lệ:** Cấu trúc `SyntaxError` mang:
    + `hasError = true`.
    + `position`: Chỉ số ký tự xảy ra lỗi (0-based index).
    + `message`: Thông báo mô tả nguyên nhân lỗi cụ thể.
    + Phương thức `formatErrorVisual()` in chuỗi biểu thức và dòng trỏ `^` trực tiếp vào vị trí lỗi.

---

### 1.3. Lý do lựa chọn cấu trúc dữ liệu và so sánh giải pháp

| Tiêu chí | Danh sách liên kết đơn tự cài đặt (`TokenList`) - **Được chọn** | Mảng động tự co giãn (`Dynamic Array`) | `std::vector` (Thư viện STL) |
| :--- | :--- | :--- | :--- |
| **Quy định của môn học** | **Hợp lệ 100%** (Tự cài đặt, không dùng STL) | **Hợp lệ** (Tự cài đặt con trỏ) | **VI PHẠM QUY CHẾ** (Bị cấm ở phần lõi) |
| **Thao tác thêm cuối (`push_back`)** | $O(1)$ (Lưu con trỏ `tail`) | $O(1)$ amortized (Cần reallocate khi đầy) | $O(1)$ amortized |
| **Cấp phát bộ nhớ** | Cấp phát từng nút theo nhu cầu, không lãng phí dung lượng mảng đệm | Cấp phát mảng nguyên khối, phải nhân đôi $2 \times capacity$ | Tương tự Dynamic Array |
| **Duyệt tuần tự (Phù hợp Shunting-yard)** | $O(N)$ tối ưu, TV1 và TV3 chỉ cần duyệt qua con trỏ `next` một chiều | $O(N)$ duyệt theo chỉ số | $O(N)$ |
| **Quản lý hủy bộ nhớ** | Destructor giải phóng vòng lặp `delete curr` sạch sẽ, không rò rỉ bộ nhớ | Phải `delete[] buffer` | Tự động |

> **Kết luận:** Lựa chọn **Danh sách liên kết đơn** với hai con trỏ `head` và `tail` là tối ưu nhất vì bài toán xử lý biểu thức chỉ yêu cầu duyệt tuần tự từ trái sang phải đúng một lượt, thêm phần tử vào cuối cực nhanh ($O(1)$), không cần truy xuất ngẫu nhiên liên tục và tiết kiệm bộ nhớ cho từng token rời rạc.

---

### 1.4. Khai báo các Struct và Class cốt lõi

```cpp
// 1. Phân loại đơn vị từ vựng
enum class TokenType {
    NUMBER,         // Số thực (42, 3.1415, 0.5)
    VARIABLE,       // Tên biến (x, y, count, ans, ...)
    FUNCTION,       // Tên hàm toán học (sin, cos, sqrt, ...)
    OPERATOR,       // Toán tử hai ngôi (+, -, *, /, %, ^)
    UNARY_MINUS,    // Toán tử một ngôi âm (-)
    LPAREN,         // Dấu ngoặc mở '('
    RPAREN,         // Dấu ngoặc đóng ')'
    COMMA,          // Dấu phẩy ','
    UNKNOWN,        // Ký tự không nhận dạng được
    END_OF_INPUT    // Đánh dấu kết thúc biểu thức
};

// 2. Cấu trúc một Token
struct Token {
    TokenType type;       // Loại token
    std::string text;     // Chuỗi đại diện gốc (vd: "3.14", "sin", "x", "+")
    double value;         // Giá trị số thực (nếu là NUMBER)
    int position;         // Vị trí cột xuất hiện trong chuỗi ban đầu
};

// 3. Nút danh sách liên kết
struct TokenNode {
    Token data;
    TokenNode* next;
    TokenNode(const Token& tok) : data(tok), next(nullptr) {}
};

// 4. Danh sách Token dùng chung cả nhóm (Singly Linked List)
class TokenList {
private:
    TokenNode* head;
    TokenNode* tail;
    int count;
public:
    TokenList();
    ~TokenList(); // Tự động delete từng Node tránh leak bộ nhớ
    void push_back(const Token& token);
    int size() const;
    void clear();
    TokenNode* getHead() const;
    const Token& operator[](int index) const;
};

// 5. Cấu trúc báo lỗi cú pháp trực quan
struct SyntaxError {
    bool hasError;
    int position;
    std::string message;
    std::string formatErrorVisual(const std::string& expression) const;
};
```

---

### 1.5. Sơ đồ tương tác giữa các module trong nhóm

```
[Người dùng / File dữ liệu]
            │
            ▼ (Chuỗi biểu thức thô)
┌───────────────────────────────────────────────┐
│       MODULE TV2 (Thành viên 2)               │
│  ┌─────────────────────────────────────────┐  │
│  │ 1. Tokenizer (Lexer)                    │  │
│  │    - Tách số, biến, hàm, toán tử        │  │
│  │    - Phân biệt (-) một ngôi / hai ngôi  │  │
│  └────────────────────┬────────────────────┘  │
│                       ▼                       │
│  ┌─────────────────────────────────────────┐  │
│  │ 2. Syntax Checker                       │  │
│  │    - Kiểm tra ngoặc cân bằng            │  │
│  │    - Kiểm tra toán hạng, toán tử kề nhau│  │
│  │    - Báo vị trí lỗi trực quan           │  │
│  └────────────────────┬────────────────────┘  │
└───────────────────────┼───────────────────────┘
                        ▼ (TokenList hợp lệ)
       ┌────────────────┴────────────────┐
       ▼                                 ▼
┌────────────────────────┐      ┌────────────────────────┐
│ MODULE TV1 (Nhóm tr.)  │      │ MODULE TV3             │
│ - Ngăn xếp tự cài đặt  │      │ - Dựng cây biểu thức   │
│ - Shunting-yard        │      │ - Duyệt NLR, LNR, LRN  │
│ - Chuyển Hậu tố/Tiền tố│      │ - Tính giá trị trên cây│
└────────────────────────┘      └────────────────────────┘
```

---

## 2. THUẬT TOÁN VÀ ĐÁNH GIÁ ĐỘ PHỨC TẠP

### 2.1. Thuật toán phân biệt Dấu trừ một ngôi (Unary Minus) và hai ngôi (Binary Minus)
Đây là phần trọng tâm kỹ thuật được phân công riêng cho TV2:
- **Quy tắc ngữ cảnh:**
  Dấu `-` là **ÂM MỘT NGÔI (`UNARY_MINUS`)** khi và chỉ khi:
  1. Nó xuất hiện ở vị trí đầu tiên của biểu thức (bỏ qua khoảng trắng đầu).
  2. Hoặc Token liền trước nó là một trong các loại sau:
     - Toán tử hai ngôi (`OPERATOR`: `+`, `-`, `*`, `/`, `%`, `^`).
     - Toán tử một ngôi (`UNARY_MINUS`).
     - Dấu ngoặc mở (`LPAREN`: `(`).
     - Dấu phẩy (`COMMA`: `,`).
- Ngược lại, nếu Token liền trước là Toán hạng (`NUMBER`, `VARIABLE`) hoặc Dấu ngoặc đóng (`RPAREN`: `)`), thì dấu `-` là **TOÁN TỬ HAI NGÔI (`OPERATOR`)** đại diện cho phép trừ.

### 2.2. Thuật toán kiểm tra cú pháp (Syntax Checking)
1. **Kiểm tra ngoặc cân bằng:** Sử dụng ngăn xếp mảng động ghi nhận chỉ số vị trí của các dấu `(`. Khi gặp `)`, nếu ngăn xếp rỗng $\rightarrow$ báo lỗi dư thừa `)` tại vị trí đó; nếu kết thúc duyệt mà ngăn xếp còn phần tử $\rightarrow$ báo lỗi thiếu `)` tại vị trí của `(`.
2. **Kiểm tra biên:**
   - Token đầu tiên không được là toán tử hai ngôi hoặc dấu phẩy.
   - Token cuối cùng không được là toán tử hoặc tên hàm.
3. **Kiểm tra chuyển trạng thái giữa 2 Token kề nhau ($T_i$ và $T_{i+1}$):**
   - Không được xuất hiện cặp ngoặc rỗng `()`.
   - Không được có hai toán tử hai ngôi liền kề (ví dụ: `+ *`, `/ /`).
   - Sau tên hàm bắt buộc phải là dấu ngoặc mở `(`.
   - Không cho phép thiếu toán tử giữa hai toán hạng liền kề (ví dụ: `5 x`, `(a+b)(c+d)`).

### 2.3. Đánh giá độ phức tạp
- **Độ phức tạp thời gian (Time Complexity):**
  - Quá trình Tokenizer quét chuỗi biểu thức có độ dài $N$ ký tự: $O(N)$.
  - Quá trình Syntax Checker duyệt danh sách $M$ tokens ($M \le N$): $O(M)$.
  - Tổng thời gian: $O(N)$ - Tuyến tính theo độ dài chuỗi biểu thức, cực kỳ tối ưu.
- **Độ phức tạp không gian (Space Complexity):**
  - Cần bộ nhớ để lưu danh sách liên kết $M$ token và ngăn xếp kiểm tra ngoặc: $O(M) \le O(N)$.
  - Đảm bảo giải phóng toàn bộ khi kết thúc.

---

## 3. BẢNG TEST CASE KIỂM THỬ CÚ PHÁP (MỤC IV.4 BÁO CÁO)

| STT | Phân loại | Biểu thức kiểm thử | Kết quả kỳ vọng | Vị trí lỗi (pos) | Thông báo lỗi chi tiết | Đánh giá |
| :---: | :--- | :--- | :---: | :---: | :--- | :---: |
| 1 | Bình thường | `3 + 5 * 2 - 8 / 4` | Hợp lệ | - | Đủ 9 tokens, nhận diện đúng toán tử `+,-,*,/` | PASS |
| 2 | Bình thường | `3.14159 * r^2 + 0.5 * a * t^2` | Hợp lệ | - | Nhận diện đúng số thực và lũy thừa `^` | PASS |
| 3 | Bình thường | `sin(x) + cos(2 * y) - sqrt(abs(z - 10))` | Hợp lệ | - | Nhận diện hàm và các cặp ngoặc lồng nhau | PASS |
| 4 | Bình thường | `-5 + 3` | Hợp lệ | - | Nhận diện `-` đầu là `UNARY_MINUS` | PASS |
| 5 | Bình thường | `10 * -3 + 4 / -2` | Hợp lệ | - | Nhận diện `-3` và `-2` có dấu âm một ngôi | PASS |
| 6 | Bình thường | `(-x + 5) * -(y + 2)` | Hợp lệ | - | Nhận diện âm một ngôi sau ngoặc mở và sau nhân | PASS |
| 7 | Bình thường | `exp(-0.5 * ((x - mu) / sigma)^2)` | Hợp lệ | - | Biểu thức phức tạp phân phối chuẩn Gauss | PASS |
| 8 | Biên | `42.0` | Hợp lệ | - | Biểu thức đơn chỉ gồm một số thực | PASS |
| 9 | Biên | `ans` | Hợp lệ | - | Biểu thức chỉ gồm một biến kết quả cũ | PASS |
| 10 | Biên | `   3   +    (  5   *  x )   ` | Hợp lệ | - | Xử lý triệt để khoảng trắng bất thường | PASS |
| 11 | Biên | `-(-(-x))` | Hợp lệ | - | Dấu âm một ngôi lồng nhau trong ngoặc | PASS |
| 12 | Sai cú pháp | `    ` | Báo lỗi | 0 | Biểu thức rỗng (không có dữ liệu) | PASS |
| 13 | Sai cú pháp | `3 + 5 @ 2` | Báo lỗi | 6 | Ký tự lạ không hợp lệ: '@' | PASS |
| 14 | Sai cú pháp | `x * $y` | Báo lỗi | 4 | Ký tự lạ không hợp lệ: '$' | PASS |
| 15 | Sai cú pháp | `3.14.15 + 2` | Báo lỗi | 4 | Số thực sai định dạng: chứa nhiều hơn 1 dấu chấm | PASS |
| 16 | Sai cú pháp | `5 + . - 2` | Báo lỗi | 4 | Dấu chấm thập phân '.' không hợp lệ | PASS |
| 17 | Sai cú pháp | `((x + 1) * 2` | Báo lỗi | 0 | Thiếu dấu ngoặc đóng ')' tương ứng với ngoặc mở '(' | PASS |
| 18 | Sai cú pháp | `(x + 1)) * 2` | Báo lỗi | 7 | Dư thừa dấu ngoặc đóng ')' | PASS |
| 19 | Sai cú pháp | `3 + () * 5` | Báo lỗi | 5 | Cặp ngoặc rỗng '()' không chứa biểu thức | PASS |
| 20 | Sai cú pháp | `* 5 + 3` | Báo lỗi | 0 | Biểu thức không thể bắt đầu bằng toán tử hai ngôi '*' | PASS |
| 21 | Sai cú pháp | `5 + 3 -` | Báo lỗi | 6 | Biểu thức không thể kết thúc bằng toán tử '-' | PASS |
| 22 | Sai cú pháp | `5 + * 3` | Báo lỗi | 4 | Hai toán tử liền nhau bất hợp lệ: '+' và '*' | PASS |
| 23 | Sai cú pháp | `( * 5 + 3 )` | Báo lỗi | 2 | Toán tử hai ngôi '*' không thể đứng sau '(' | PASS |
| 24 | Sai cú pháp | `( 5 + )` | Báo lỗi | 4 | Toán tử '+' thiếu toán hạng bên phải trước ')' | PASS |
| 25 | Sai cú pháp | `sin 5 + 2` | Báo lỗi | 4 | Tên hàm 'sin' phải theo sau bởi dấu ngoặc mở '(' | PASS |
| 26 | Sai cú pháp | `5 x + 3 y` | Báo lỗi | 2 | Thiếu toán tử giữa '5' và 'x' | PASS |
| 27 | Sai cú pháp | `--5` | Báo lỗi | 1 | Không hỗ trợ nhiều dấu âm một ngôi liên tiếp: '--' | PASS |
