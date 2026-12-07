# QA Checklist — Kiểm Thử Thủ Công PRO_CTDL_3

Chạy `build\library_app.exe` trên Windows với dữ liệu mẫu sạch. Đánh dấu `[x]` khi kết quả đúng như mong đợi.

## 1. Đăng nhập

| # | Thao tác | Kết quả mong đợi | Đạt |
|---|---|---|---|
| 1.1 | Mở chương trình | Khung `*` "DANG NHAP HE THONG" màu xanh lơ, dòng `User:` / `Password:` | [ ] |
| 1.2 | Gõ mật khẩu | Mỗi ký tự hiển thị `*` | [ ] |
| 1.3 | Bấm Backspace khi gõ mật khẩu | Xóa đúng 1 dấu `*` | [ ] |
| 1.4 | Bấm phím mũi tên / F1 trong ô Password | Không xuất hiện ký tự lạ | [ ] |
| 1.5 | Nhập sai 1 lần | Báo đỏ "Sai user hoac password! Con 2 lan thu." | [ ] |
| 1.6 | Nhập sai 3 lần | Báo "Ban da nhap sai 3 lan..." và thoát | [ ] |
| 1.7 | Bấm ESC khi đang gõ User | Thoát chương trình ngay | [ ] |
| 1.8 | Bấm ESC khi đang gõ Password | Thoát chương trình ngay | [ ] |
| 1.9 | Đăng nhập `user1` / `12345678` | Báo xanh "Dang nhap thanh cong", vào Menu chính | [ ] |

## 2. Quản lý sách

| # | Thao tác | Kết quả mong đợi | Đạt |
|---|---|---|---|
| 2.1 | Hiển thị sách | Bảng đủ 9 cột, không vỡ khung; sách sẵn sàng xanh, đang mượn đỏ; có dòng tổng kết | [ ] |
| 2.2 | Thêm sách hợp lệ | Báo thành công; dòng mới ở **cuối** `Sach.txt`, tình trạng `0` | [ ] |
| 2.3 | Thêm sách trùng mã `S001` | "Sach da ton tai", không thêm | [ ] |
| 2.4 | Giá bán `abc` / `0` / `-5` | Báo lỗi, hủy chức năng | [ ] |
| 2.5 | Năm phát hành `999` hoặc năm sau | Báo lỗi | [ ] |
| 2.6 | Số trang `0` | Báo lỗi | [ ] |
| 2.7 | Ngày nhập kho `31/02/2026` hoặc ngày mai | Báo lỗi | [ ] |
| 2.8 | Nhập ký tự `|` vào tên sách | Báo lỗi | [ ] |
| 2.9 | Bấm ESC giữa lúc thêm sách | "Ban da huy chuc nang dang thuc hien" | [ ] |
| 2.10 | Xóa sách đang mượn `S003` | "Khong the xoa sach do sach dang duoc muon" | [ ] |
| 2.11 | Xóa sách không tồn tại | Báo không tìm thấy | [ ] |
| 2.12 | Xóa sách `S007` (trả lời Y) | Thành công; `Sach.txt` được ghi đè, không còn S007 | [ ] |
| 2.13 | Tìm theo mã `S002` | Ra đúng 1 sách | [ ] |
| 2.14 | Tìm theo tên `GIAI` | Ra các sách có "giai" (không phân biệt hoa/thường) | [ ] |
| 2.15 | Tìm theo tác giả `nguyen` | Ra các sách của tác giả có "Nguyen" | [ ] |

## 3. Quản lý phiếu mượn

| # | Thao tác | Kết quả mong đợi | Đạt |
|---|---|---|---|
| 3.1 | Hiển thị phiếu mượn | Bảng 6 cột; `1 - Dang muon` đỏ, `0 - Da tra` xanh; ngày quá hạn vàng | [ ] |
| 3.2 | Mượn `S002` cho `BD005` | Phiếu số = max + 1; ngày phải trả = hôm nay + 7 | [ ] |
| 3.3 | Kiểm tra file | `Sach.txt`: S002 tình trạng = số phiếu; `PhieuMuon.txt` có dòng mới tình trạng 1 | [ ] |
| 3.4 | Mượn sách đang mượn | Bị chặn | [ ] |
| 3.5 | Mượn với mã bạn đọc không tồn tại | Bị chặn | [ ] |
| 3.6 | Trả phiếu vừa tạo | Phiếu & sách về `0`, 2 file được cập nhật | [ ] |
| 3.7 | Trả lại phiếu đã trả | Bị chặn | [ ] |
| 3.8 | Số phiếu nhập chữ `abc` | Báo lỗi | [ ] |

## 4. Quản lý bạn đọc

| # | Thao tác | Kết quả mong đợi | Đạt |
|---|---|---|---|
| 4.1 | Hiển thị bạn đọc | Bảng 3 cột + tổng số | [ ] |
| 4.2 | Thêm bạn đọc mới (Enter lấy hôm nay) | Ghi nối cuối `BanDoc.txt` | [ ] |
| 4.3 | Thêm trùng mã `BD001` | Báo "Ban doc da ton tai" | [ ] |
| 4.4 | Bạn đọc vừa thêm mượn được sách ngay | Thành công | [ ] |

## 5. Yêu cầu chung

| # | Thao tác | Kết quả mong đợi | Đạt |
|---|---|---|---|
| 5.1 | Sau mỗi chức năng | Hiện `[1] Tiep tuc chon chuc nang khac` / `[0] Thoat chuong trinh` | [ ] |
| 5.2 | Nhập lựa chọn menu `9` hoặc `a` | Báo lỗi, cho chọn lại | [ ] |
| 5.3 | Tắt chương trình rồi mở lại | Dữ liệu vừa thêm/sửa vẫn còn | [ ] |
| 5.4 | Chạy từ trong thư mục `build\` | Vẫn tìm được thư mục `data\` | [ ] |
