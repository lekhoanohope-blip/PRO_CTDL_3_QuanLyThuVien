# PRO_CTDL_3 — Hệ Thống Quản Lý Thư Viện (C++ OOP + Template + STL)

Chương trình Console C++ quản lý hoạt động hằng ngày của thư viện: đăng nhập, quản lý sách, quản lý bạn đọc, mượn/trả sách, tìm kiếm sách. Toàn bộ dữ liệu được lưu trong các file `.txt` thuộc thư mục `data/`.

Nhóm thực hiện: **Khoa** (nhóm trưởng), **Nhật**, **Hiếu**, **Vinh**.

---

## 1. Cách chạy nhanh nhất (Windows)

1. Cài **g++** (khuyên dùng MSYS2 UCRT64 hoặc MinGW-w64) và thêm vào `PATH`.
2. Nhấp đúp file **`build.bat`** → script sẽ tự biên dịch, chạy bộ kiểm thử tự động rồi mở chương trình.

### Tài khoản đăng nhập mẫu (`data/Admin.txt`)

| User | Password |
|---|---|
| `admin` | `123456` |
| `user1` | `12345678` |
| `thuthu` | `thuvien2026` |

---

## 2. Biên dịch thủ công bằng g++ (PowerShell / CMD)

```powershell
# Tạo thư mục build (nếu chưa có)
mkdir build

# Biên dịch chương trình chính (0 errors, 0 warnings)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Date.cpp src/Validation.cpp src/Models.cpp src/LibraryService.cpp src/ConsoleUI.cpp src/AppController.cpp src/main.cpp -o build/library_app.exe

# Chạy chương trình
.\build\library_app.exe

# Biên dịch & chạy bộ kiểm thử tự động (97 ca kiểm thử)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Date.cpp src/Validation.cpp src/Models.cpp src/LibraryService.cpp tests/test_runner.cpp -o build/test_runner.exe
.\build\test_runner.exe
```

> Chương trình tự tìm thư mục `data/` khi được chạy từ thư mục gốc, từ `build/` hoặc từ `x64/Debug` của Visual Studio.

## 3. Chạy bằng Visual Studio (không cần cấu hình)

1. Giải nén file zip ra một thư mục bất kỳ.
2. Nhấp đúp file **`QuanLyThuVien.sln`** → Visual Studio mở sẵn project (đã cấu hình C++17, thư mục `include`, 7 file `.cpp`).
3. Nhấn **Ctrl + F5** để chạy. Đăng nhập `user1` / `12345678`.

> Project dùng toolset mặc định của máy nên mở được trên Visual Studio 2019, 2022 và 2026. File chạy được tạo tại `build\library_app.exe` — lần sau có thể nhấp đúp file này để chạy mà không cần mở Visual Studio (cần giữ thư mục `data\` nằm cạnh thư mục `build\`).

## 4. Chạy bằng Dev-C++

1. File → New → Project → **Console Application (C++)**, xóa file `main.cpp` mặc định.
2. Project → Add to Project: chọn toàn bộ file trong `src/` (trừ `tests/test_runner.cpp`).
3. Project → Project Options → Directories → **Include Directories**: thêm thư mục `include`.
4. Project Options → Parameters → C++ compiler: thêm `-std=c++11` (hoặc `-std=c++17` nếu trình biên dịch hỗ trợ).
5. Lưu project ở thư mục gốc (cùng cấp với `data/`) rồi nhấn **F11**.

> Mã nguồn chương trình chính chỉ dùng tính năng C++11 nên chạy được cả với Dev-C++ bản cũ. Riêng bộ kiểm thử `tests/test_runner.cpp` dùng `<filesystem>` nên cần g++ ≥ 9 hoặc Visual Studio 2019+.

---

## 5. Chức năng chương trình

| Menu | Chức năng | Ràng buộc chính |
|---|---|---|
| **Đăng nhập** | Khung `*` "DANG NHAP HE THONG", mật khẩu hiển thị `*` | Sai 3 lần → tự thoát; nhấn **ESC** → thoát ngay; phím mũi tên/F1–F12 bị bỏ qua |
| **1. Quản lí sách** | Hiển thị (9 cột, có màu) · Thêm · Xóa · Tìm kiếm theo Mã/Tên/Tác giả | Trùng mã → *"Sach da ton tai"*; giá, số trang > 0; năm ∈ [1000, năm hiện tại]; ngày nhập kho ≤ hôm nay; thêm = **ghi nối** cuối `Sach.txt`; chỉ xóa khi tình trạng = 0, xóa = **ghi đè** `Sach.txt` |
| **2. Quản lí phiếu mượn** | Hiển thị (6 cột, có màu) · Mượn sách · Trả sách | Số phiếu = lớn nhất + 1 (bắt đầu từ 1); ngày phải trả = ngày mượn + 7; sách phải có tình trạng 0 và bạn đọc phải tồn tại; cập nhật đồng bộ `Sach.txt` + `PhieuMuon.txt` (có rollback khi lỗi ghi file) |
| **3. Quản lí bạn đọc** *(mở rộng)* | Hiển thị · Thêm bạn đọc | Mã bạn đọc duy nhất; họ tên không rỗng; ngày đăng ký ≤ hôm nay |

**Yêu cầu chung:** sau mỗi chức năng chọn `[1] Tiep tuc` hoặc `[0] Thoat chuong trinh`; khi có lỗi chương trình thông báo, hủy chức năng đang làm và cho chọn lại; nhấn **ESC** khi đang nhập để hủy chức năng; mọi trường văn bản không được chứa ký tự `|`.

### Bảng màu giao diện

| Thành phần | Màu |
|---|---|
| Khung `*` và tiêu đề màn hình | Xanh lơ sáng |
| Nhãn nhập liệu (`User:`, `Ma sach:`…) | Vàng |
| Số lựa chọn menu `[1]`, `[2]` | Vàng sáng |
| Thông báo thành công `[OK]` | Xanh lá |
| Thông báo lỗi `[LOI]` | Đỏ |
| Tiêu đề cột bảng | Chữ trắng nền xanh dương |
| `0 - San sang` / `0 - Da tra` | Xanh lá |
| `<SoPhieu> - Dang muon` / `1 - Dang muon` | Đỏ |
| Ngày phải trả đã quá hạn | Vàng |

---

## 6. Cấu trúc dự án

```text
├── QuanLyThuVien.sln         # Mo bang Visual Studio -> Ctrl + F5
├── build.bat                 # Bien dich + test + chay bang g++ (Windows)
├── SPEC.md                   # Dac ta ky thuat
├── tasks/                    # Ke hoach, todo, phan cong nhom
├── docs/                     # Bao cao Word, kich ban video, QA checklist
├── data/                     # Admin.txt, Sach.txt, BanDoc.txt, PhieuMuon.txt
├── include/
│   ├── Date.h                # Lop Date: kiem tra ngay, nam nhuan, +7 ngay, so sanh
│   ├── Validation.h          # Tien ich chuan hoa + Function Template parseNumberInRange<T>
│   ├── Entity.h              # Lop co so truu tuong Entity (da hinh)
│   ├── Models.h              # Admin, Book, Reader, Loan (ke thua Entity) + ServiceResult
│   ├── Repository.h          # Class Template Repository<T, KeyType> (std::list + std::map)
│   ├── LibraryService.h      # Nghiep vu: dang nhap, sach, ban doc, phieu muon
│   ├── ConsoleUI.h           # Giao dien: mau sac, khung, bang, che mat khau, ESC
│   └── AppController.h       # Dieu phoi menu
├── src/                      # Cai dat .cpp tuong ung + main.cpp
└── tests/test_runner.cpp     # 97 ca kiem thu tu dong
```

## 7. Thiết kế OOP & Template (tóm tắt)

- **Kế thừa & đa hình:** `Admin`, `Book`, `Reader`, `Loan` kế thừa lớp trừu tượng `Entity` và cài đặt `serialize()`, `getEntityType()` (`override`). `Repository` gọi `serialize()` qua tham chiếu `const Entity&`.
- **Đóng gói:** mọi thuộc tính `private` (tiền tố `m_`), truy cập qua getter `const`; `Date` tự đảm bảo luôn hợp lệ.
- **Class Template `Repository<T, KeyType>`:** dùng chung cho cả 4 thực thể (`Repository<Book, std::string>`, `Repository<Loan, int>`…); `std::list` giữ thứ tự bản ghi + `std::map` tra cứu khóa O(log n); `static_assert` bắt buộc `T` kế thừa `Entity`.
- **Function Templates:** `parseNumberInRange<T>` (đọc số nguyên an toàn, chống tràn số), `Repository::findWhere<Predicate>` (lọc theo điều kiện), `ConsoleUI::readValidatedField<T, Parser>` (nhập liệu có kiểm tra), `toKey<Option>` (hiển thị lựa chọn menu).
- **Tách tầng:** `LibraryService` không dùng `cin/cout` → kiểm thử tự động 100% nghiệp vụ; mọi lệnh Windows (`<windows.h>`, `<conio.h>`) nằm gọn trong `ConsoleUI.cpp`.

## 8. C++ Coding Standard

- Header guard `LIBRARY_<TEN_FILE>_H` cho mọi file `.h`.
- `using namespace std;` **chỉ** trong file `.cpp`; file `.h` ghi tường minh `std::`.
- Đặt tên: lớp `PascalCase`, hàm/biến `camelCase`, thuộc tính `m_`, hằng số `UPPER_SNAKE_CASE`.
- Không magic number: mọi giá trị nghiệp vụ là hằng `constexpr` hoặc `enum`.
- `const`-correctness, truyền tham chiếu `const&`, thụt lề 4 dấu cách, comment `///`.
- Biên dịch **0 errors, 0 warnings** với `-Wall -Wextra -Wpedantic` (đã kiểm tra trên g++ và clang++).
