# BTL CTDL&GT - Đề tài 8: Máy tính biểu thức và cây biểu thức

## 1. Giới thiệu

Chương trình máy tính biểu thức sử dụng C++17, ngăn xếp, cây nhị phân và bảng băm tự cài đặt.

## 2. Phân công nhiệm vụ

- TV1: Ngăn xếp, chuyển đổi biểu thức, tính giá trị và tích hợp chương trình.
- TV2: Tách token và kiểm tra cú pháp.
- TV3: Xây dựng và duyệt cây biểu thức.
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

## 8. Chức năng chương trình

- Kiểm tra cú pháp biểu thức và báo vị trí lỗi.
- Chuyển trung tố sang hậu tố và tiền tố.
- Tính giá trị biểu thức.
- Hỗ trợ số thực, biến và dấu âm một ngôi.
- Hỗ trợ các toán tử +, -, *, /, %, ^.
- Hỗ trợ các hàm sin, cos, tan, cot, sqrt, abs, ln, log, exp.
- Xây dựng cây biểu thức và in theo mức.
- Duyệt cây NLR, LNR, LRN.
- Gán, hiển thị và xóa biến.
- Đọc và lưu dữ liệu tại data/variables.txt.

## 9. Quy định mã nguồn

Sử dụng C++17. Các cấu trúc dữ liệu chính phải tự cài đặt. Không sử dụng vector, list, stack, queue, map, set, sort, find của STL cho phần lõi.

Không biên dịch đồng thời các tệp chứa nhiều hàm main().
