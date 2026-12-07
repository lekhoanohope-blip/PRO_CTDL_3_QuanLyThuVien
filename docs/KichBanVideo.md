# Kịch Bản Quay Video Báo Cáo — PRO_CTDL_3 (Quản Lý Thư Viện)

- **Hình thức:** họp Google Meet, cả 4 thành viên cùng trình bày, bấm Record.
- **Thời lượng mục tiêu:** 7–8 phút.
- **Máy chạy demo chính:** 1 máy share màn hình (đề xuất máy của Khoa), các bạn khác nói theo phần của mình.

## 0. Chuẩn bị trước khi bấm Record

- [ ] Chép lại thư mục `data/` từ file zip gốc để dữ liệu mẫu sạch (10 sách, 6 bạn đọc, 4 phiếu mượn).
- [ ] Chạy `build.bat` một lần để chắc chắn đã biên dịch được `build/library_app.exe` và `build/test_runner.exe`.
- [ ] Phóng to cỡ chữ Console lên 18–20pt, kéo cửa sổ đủ rộng (≥ 120 cột) để bảng sách không bị xuống dòng.
- [ ] Mở sẵn VS Code với các file: `include/Entity.h`, `include/Repository.h`, `include/Models.h`, `data/Sach.txt`, `data/PhieuMuon.txt`.
- [ ] Tắt thông báo Zalo/Messenger/Windows; thử mic của cả 4 bạn.

---

## Cảnh 1 — Mở đầu (0:00 – 0:50) · **Vinh**

**Màn hình:** slide tiêu đề hoặc file `README.md`.

> "Em chào thầy/cô. Nhóm em gồm 4 thành viên: Khoa, Nhật, Hiếu và Vinh. Đề tài nhóm em bốc thăm được là **Project 3 — mã PRO_CTDL_3: Chương trình quản lý thư viện**. Chương trình cho phép nhân viên thư viện đăng nhập, quản lý sách, quản lý bạn đọc, lập phiếu mượn và trả sách. Toàn bộ dữ liệu được lưu trong 4 file: `Admin.txt`, `Sach.txt`, `BanDoc.txt` và `PhieuMuon.txt`. Nhóm em sẽ trình bày theo 4 tiêu chí chấm: hướng đối tượng và template, coding standard, chức năng và ràng buộc dữ liệu, sau đó là phần demo."

## Cảnh 2 — Kiến trúc OOP & Template (0:50 – 2:30) · **Khoa**

**Màn hình:** VS Code.

1. Mở `include/Entity.h`:
   > "Lớp trừu tượng `Entity` có hàm hủy ảo và 2 hàm thuần ảo `serialize()` và `getEntityType()`. Bốn lớp `Admin`, `Book`, `Reader`, `Loan` kế thừa `Entity` và override 2 hàm này — đây là phần kế thừa và đa hình."
2. Mở `include/Models.h`, chỉ vào lớp `Book`:
   > "Mọi thuộc tính đều `private` có tiền tố `m_`, truy cập qua getter `const`. Lớp `Date` đóng gói ngày tháng, tự kiểm tra năm nhuận và cộng 7 ngày qua cuối tháng, cuối năm."
3. Mở `include/Repository.h`:
   > "Đây là **class template `Repository<T, KeyType>`** dùng chung cho cả 4 thực thể. Bên trong kết hợp `std::list` — danh sách liên kết kép giữ đúng thứ tự bản ghi, xóa O(1) — và `std::map` — cây đỏ đen để tra cứu theo khóa O(log n) và đảm bảo khóa không trùng. `static_assert` bắt buộc T phải kế thừa `Entity`. Ngoài ra còn có member template `findWhere<Predicate>` dùng để tìm sách theo tên, theo tác giả, và function template `parseNumberInRange<T>` dùng chung cho `int` và `long long`."

## Cảnh 3 — Coding Standard & Kiểm thử tự động (2:30 – 3:30) · **Hiếu**

**Màn hình:** Terminal tại thư mục gốc.

1. Chạy lệnh build trong `README.md`:
   > "Nhóm em biên dịch với cờ `-Wall -Wextra -Wpedantic` và kết quả là **0 lỗi, 0 cảnh báo**. Quy chuẩn nhóm áp dụng: header guard cho mọi file `.h`, `using namespace std` chỉ đặt trong file `.cpp`, đặt tên lớp PascalCase, hàm camelCase, thuộc tính `m_`, hằng số viết hoa và không dùng magic number."
2. Chạy `.\build\test_runner.exe`:
   > "Bộ kiểm thử tự động có **97 ca kiểm thử**, kiểm tra lớp Date, Validation, Repository và toàn bộ nghiệp vụ mượn trả, kể cả trường hợp ghi file lỗi thì dữ liệu được rollback. Tất cả đều Pass."

## Cảnh 4 — Demo Đăng nhập & Quản lý sách (3:30 – 5:15) · **Nhật**

**Màn hình:** chạy `.\build\library_app.exe`.

1. **Đăng nhập sai:** gõ `user1` / `abc` → báo lỗi đỏ *"Sai user hoac password! Con 2 lan thu"*.
   > "Mật khẩu được che bằng dấu sao, bấm phím mũi tên cũng không sinh ký tự rác. Nếu sai 3 lần chương trình tự thoát, và bấm ESC thì thoát ngay."
2. **Đăng nhập đúng:** `user1` / `12345678` → vào Menu chính.
3. **1 → 1 Hiển thị sách:** bảng 9 cột, sách sẵn sàng màu xanh, sách đang mượn màu đỏ.
4. **Thêm sách:** `1 → 2`, nhập `S011 | Giai tich 1 | Nguyen Dinh Tri | Giao duc | 85000 | 2019 | 280 | (Enter = hôm nay)` → thông báo xanh. Chuyển qua VS Code mở `data/Sach.txt` → dòng S011 nằm ở **cuối file** (ghi nối).
5. **Thêm trùng mã:** nhập `S002` → *"Sach da ton tai"* và hủy chức năng → chọn `1` để tiếp tục.
6. **Tìm kiếm:** `1 → 4 → 2`, từ khóa `giai` → tìm được "Giai tich 1" và "Cau truc du lieu va giai thuat" (không phân biệt hoa thường).

## Cảnh 5 — Demo Bạn đọc & Ràng buộc dữ liệu (5:15 – 6:15) · **Hiếu**

1. **3 → 2 Thêm bạn đọc:** `BD007 | Hoang Van Long | Enter` → thành công, mở `BanDoc.txt` cho thấy dòng mới ở cuối.
2. **Ràng buộc:**
   - Thêm sách với giá bán `-5` → báo lỗi đỏ và hủy chức năng.
   - Năm phát hành `2030` → báo lỗi (không được ở tương lai).
   - Xóa sách `S003` (đang được mượn) → *"Khong the xoa sach do sach dang duoc muon"*.

## Cảnh 6 — Demo Mượn / Trả sách (6:15 – 7:30) · **Khoa**

1. **2 → 2 Mượn sách:** mã sách `S011`, mã bạn đọc `BD007` → tạo **phiếu số 5**, ngày mượn hôm nay, ngày phải trả +7 ngày.
   > "Số phiếu bằng số phiếu lớn nhất cộng 1, tình trạng phiếu là 1, tình trạng sách được cập nhật bằng số phiếu."
2. Mở `Sach.txt` (S011 có tình trạng `5`) và `PhieuMuon.txt` (dòng `5|BD007|S011|...|1`) → chứng minh 2 file được cập nhật đồng bộ.
3. Mượn lại `S011` → bị chặn vì sách đang được mượn.
4. **2 → 3 Trả sách:** nhập số phiếu `5` → phiếu và sách đều về `0`. Trả lại phiếu `5` lần nữa → bị chặn.
5. **1 → 3 Xóa sách** `S011` → xóa thành công, `Sach.txt` được ghi đè và không còn S011.

## Cảnh 7 — Kết luận (7:30 – 8:00) · **Vinh**

> "Tóm lại, chương trình của nhóm em đáp ứng đầy đủ các chức năng của đề bài: đăng nhập có che mật khẩu và phím ESC, quản lý sách, quản lý phiếu mượn, thêm phần quản lý bạn đọc và tìm kiếm sách. Mã nguồn cài đặt theo hướng đối tượng với class template `Repository`, tuân thủ coding standard và có 97 ca kiểm thử tự động. Hạn chế là giao diện chỉ hiển thị tiếng Việt không dấu để tránh lỗi font trên Console Windows; hướng phát triển là thêm chức năng sửa thông tin sách và tính tiền phạt trả trễ. Nhóm em xin cảm ơn thầy/cô đã lắng nghe."
