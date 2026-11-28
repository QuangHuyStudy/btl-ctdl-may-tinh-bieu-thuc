# BTL CTDL&GT - Đề tài 8: Máy tính biểu thức và cây biểu thức

## 1. Giới thiệu

Chương trình máy tính biểu thức sử dụng C++17, ngăn xếp,
mảng động, cây nhị phân, hàng đợi và bảng băm tự cài đặt.

Chương trình hỗ trợ tính toán, chuyển đổi biểu thức,
xây dựng cây biểu thức, rút gọn biểu thức và tính đạo hàm
theo một biến.

## 2. Phân công nhiệm vụ

- TV1: Ngăn xếp, chuyển đổi biểu thức, tính giá trị,
  tích hợp chương trình và các chức năng nâng cao.
- TV2: Tách token và kiểm tra cú pháp.
- TV3: Xây dựng, duyệt cây biểu thức, rút gọn và đạo hàm.
- TV4: Bảng băm, quản lý biến, đọc ghi dữ liệu và thực nghiệm.

## 3. Yêu cầu môi trường

- Trình biên dịch GCC/G++ hỗ trợ C++17.
- Visual Studio Code hoặc môi trường C++ tương đương.
- Thực hiện các lệnh tại thư mục gốc của dự án.

## 4. Biên dịch chương trình chính

```bash
g++ -std=c++17 -Icore/tv1_stack_converter -Icore/tv2_tokenizer -Icore/tv3_tree -Icore/tv4_hashtable core/tv1_stack_converter/main.cpp core/tv1_stack_converter/converter.cpp core/tv1_stack_converter/evaluator.cpp core/tv2_tokenizer/token.cpp core/tv2_tokenizer/tokenizer.cpp core/tv2_tokenizer/syntax_checker.cpp core/tv3_tree/expr_tree.cpp core/tv4_hashtable/HashTable.cpp -o calc.exe
```

## 5. Chạy chương trình trên Windows

```powershell
.\calc.exe
```

### Menu chương trình

```text
===== MAY TINH BIEU THUC =====
1. Nhap bieu thuc va tinh
2. Gan bien
3. Xem cac bien
4. Xoa bien
5. Rut gon bieu thuc
6. Tinh dao ham theo bien
0. Thoat
```

## 6. Kiểm thử riêng TV1

```bash
g++ -std=c++17 -Icore/tv1_stack_converter -Icore/tv2_tokenizer -Icore/tv4_hashtable core/tv1_stack_converter/test_tv1.cpp core/tv1_stack_converter/converter.cpp core/tv1_stack_converter/evaluator.cpp core/tv2_tokenizer/token.cpp core/tv4_hashtable/HashTable.cpp -o test_tv1.exe
```

```powershell
.\test_tv1.exe
```

## 7. Chạy thực nghiệm TV4

```bash
g++ -std=c++17 core/tv4_hashtable/main.cpp core/tv4_hashtable/HashTable.cpp -o benchmark.exe
```

```powershell
.\benchmark.exe
```

Chọn chức năng 5 để đo thời gian thực nghiệm.

Các kích thước dữ liệu thực nghiệm:

- 1.000 biến.
- 10.000 biến.
- 100.000 biến.

So sánh thời gian thực hiện 1.000 lượt tra cứu
giữa bảng băm và danh sách liên kết đơn.

## 8. Chức năng cơ bản

- Kiểm tra cú pháp biểu thức và báo vị trí lỗi.
- Chuyển trung tố sang hậu tố và tiền tố.
- Tính giá trị biểu thức.
- Hỗ trợ số thực, biến và dấu âm một ngôi.
- Hỗ trợ các toán tử +, -, *, /, %, ^.
- Hỗ trợ các hàm sin, cos, tan, cot, sqrt, abs, ln, log, exp.
- Xây dựng cây biểu thức và in theo mức.
- Duyệt cây NLR, LNR, LRN.
- Đếm số nút và tính chiều cao cây.
- Gán, cập nhật, hiển thị và xóa biến.
- Đọc và lưu dữ liệu tại data/variables.txt.
- Duy trì độ chính xác của kiểu double khi lưu biến.

## 9. Chức năng nâng cao

### 9.1. Rút gọn biểu thức trên cây

Chọn chức năng 5 và nhập biểu thức cần rút gọn.

Các ví dụ:

| Biểu thức ban đầu | Kết quả mong đợi |
|---|---|
| x*1 | x |
| 0+x | x |
| x+0 | x |
| x-0 | x |
| x/1 | x |
| x^1 | x |
| (x*1)+0 | x |
| 2+3*4 | 14 |

Chương trình thực hiện rút gọn trực tiếp trên cây biểu thức,
giải phóng các nút không cần thiết và hiển thị cây kết quả.

### 9.2. Tính đạo hàm theo một biến

Chọn chức năng 6, nhập biểu thức và tên biến cần tính đạo hàm.

Các ví dụ đạo hàm theo biến x:

| Biểu thức | Đạo hàm mong đợi |
|---|---|
| x^2 | 2*x |
| x^3+2*x | 3*x^2+2 |
| x*y | y |
| sin(x) | cos(x) |
| cos(x) | -sin(x) |
| ln(x) | 1/x |
| exp(x) | exp(x) |
| 5 | 0 |

Chương trình xây dựng cây đạo hàm mới,
rút gọn kết quả và giữ nguyên cây biểu thức ban đầu.

Không cần gán giá trị cho biến trước khi thực hiện
rút gọn hoặc tính đạo hàm.

### 9.3. Lưu ý

- Rút gọn được áp dụng trên miền xác định của biểu thức gốc.
- Đạo hàm được áp dụng trên miền khả vi phù hợp.
- Chưa hỗ trợ tính đạo hàm đối với toán tử %.

## 10. Kết quả kiểm thử trên Windows

| Chức năng | Đầu vào | Kết quả thực tế |
|---|---|---|
| Tính biểu thức | (3+4)*2 | 14 |
| Lưu và đọc lại số thực | testp-1.234567890123 | 0 |
| Rút gọn | (x*1)+0 | x |
| Đạo hàm theo x | x^3+2*x | 3*x^2+2 |

## 11. Quy định mã nguồn

- Sử dụng C++17.
- Các cấu trúc dữ liệu chính phải tự cài đặt.
- Không sử dụng vector, list, stack, queue, map, set,
  unordered_map, priority_queue, sort, find của STL
  cho phần lõi.
- Giải phóng bộ nhớ cấp phát động sau khi sử dụng.
- Không biên dịch đồng thời các tệp chứa nhiều hàm main().
