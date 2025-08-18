# DỰ ÁN GAME SCRABBLE MÔN HỌC LẬP TRÌNH NÂNG CAO  
  
### CREDITS  
**Nhóm 10**: Nguyễn Hữu Thắng-22027151  
             Nguyễn Anh Vũ-22028068  
             Phạm Thị Tùng Chi-22024525  
             Nguyễn Minh Quang Hiếu-21020532  
  
![StartScreen](assets/start.png)  
  
### GIỚI THIỆU
Đây là một game Scrabble viết bằng C++ và SDL2.  
Game hỗ trợ:  
-Bàn cờ Scrabble 15x15 với các ô đặc biệt (TW, TL, DW, DL).  
-Túi chữ (TileBag) và điểm số cho từng chữ cái.  
-Người chơi có rack gồm 7 chữ, có thể kéo thả lên bảng.  
-Tính điểm theo luật Scrabble.  
-Kiểm tra từ hợp lệ bằng dictionary.txt.  
-Hỗ trợ nhiều người chơi (luân phiên lượt).  
  
### KIẾN TRÚC CHƯƠNG TRÌNH  
Các lớp chính:  
-Board: Quản lý bàn cờ, loại ô đặc biết, tính điểm từ.  
-Player: quản lý rack của người chơi và điểm số.  
-Tile: đại diện cho 1 ô chữ (ký tự, điểm, hình ảnh).  
-TileBag: quản lý túi chữ, rút/chia chữ.  
-Dictionary: kiểm tra từ có hợp lệ không.  
-StartScreen: hiển thị màn hình bắt đầu game.  
  
Luồng xử lý chính:  
1.Hiển thị màn hình Start.  
2.Khởi tạo Board, TileBag, Dictionary, Player1, Player2.  
3.Trong vòng lặp game:  
-Vẽ bàn cờ và rack hiện tại.  
-Người chơi kéo chữ lên board.  
-Khi submit: kiểm tra từ trong dictionary + tính điểm.  
-Cập nhật điểm, refill rack, đổi lượt.  
4.Game kết thúc khi hết chữ trong túi hoặc người chơi quit.  
  
### CÀI ĐẶT  
Yêu cầu:  
-C++ 11 trở lên.  
-SDL2 2.0.12 và SDL2_image 2.0.4  
  
**Build** (Windows + MigGW/MSYS2)  
Sử dụng Makefile có sẵn:  
/mingw32-make/  
Kết quả sẽ tạo ra file main.exe  
  
### CÁCH CHƠI  
1.Mỗi người chơi bắt đầu với 7 chữ cái trong rack  
2.Kéo thả chữ cái từ rack lên bảng để tạo từ hợp lệ  
3.Nhấn Enter để submit:  
-Nếu hợp lệ -> tính điểm và refill rack.  
-Nếu không hợp lệ -> rollback.  
4.LƯợt sẽ đổi cho người chơi tiếp theo.  
5.Game sẽ kết thúc khi hết chữ trong TileBag hoặc người chơi dừng lại  