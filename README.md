# KTLT_243 - Assignment 1: Dragon (Part 1)

Dự án này là bài làm Assignment 1 môn CO1027 (Kỹ thuật lập trình) với đề tài Dragon v1.1.
Mục tiêu của repo là để tham khảo cấu trúc bài, cách build, cách test, và hiện thực các hàm trong dragon.cpp / dragon.h.

## Tài liệu gốc

- VI_243_CO1027__Assignment___Dragon_v1_1.pdf

## Cấu trúc thư mục

- initial_v1/main.h: Thư viện được phép sử dụng
- initial_v1/dragon.h: Khai báo struct Dragon và các prototype hàm cần làm
- initial_v1/dragon.cpp: Hiện thực các task
- initial_v1/main.cpp: File test thủ công (có nhiều đoạn test đang comment)
- initial_v1/tnc_tc_XX_input.txt: Các input mẫu để test Task 1
- initial_v1/run.sh: Lệnh build nhanh

## Các hàm đã hiện thực

Trong dragon.cpp hiện tại đã có đầy đủ các hàm theo đề:

1. readFile
2. findKthStrongestDragon
3. compatibilityCheck
4. printCompatibilityTable
5. buddyMatching
6. computeChallengeTime
7. fighterDamage
8. findHeritageLocation
9. findKeyLocation
10. totalTime

## Tóm tắt yêu cầu theo đề PDF

1. Task 1 - readFile
- Đọc file txt 7 dòng theo format đề bài
- Kiểm tra lỗi và trả mã lỗi đúng theo bảng quy định
- Clamp giá trị temperament, ammo, damage theo range

2. Task 2 - findKthStrongestDragon
- Lọc rồng có temperament >= T
- Tính power theo công thức riêng từng loại rồng
- Nếu trùng power, ưu tiên con xuất hiện trước

3. Task 3.1 - compatibilityCheck
- Tính compatibility = (10 - abs(temp - skill)) / 2
- In bảng đánh giá Compatible / Not Compatible

4. Task 3.2 - buddyMatching
- Ghép mỗi warrior với 1 rồng tốt nhất chưa bị chọn
- Chỉ in kết quả khi compatibility > 4

5. Task 4 - computeChallengeTime
- Tính tổng thời gian hoàn thành thử thách trên map 10x10
- Sắp xếp tăng dần theo thời gian và in top 4 warrior nhanh nhất

6. Task 5.1 - fighterDamage
- Tính damage theo công thức:
  damage = dragonDamage * ammo + warriorSkill * 5

7. Task 5.2 - findHeritageLocation, findKeyLocation, totalTime
- Tìm kho báu (saddle point)
- Tìm chìa khóa (tâm của ma trận con 3x3 có tổng lớn nhất)
- Mô phỏng di chuyển zig-zag, xử lý ô đặc biệt, HP, tổng thời gian và path

## Cách build và run

### Cách 1: Dùng task trong VS Code
Workspace đã có sẵn task build:
- C/C++: g++.exe build active file
- C/C++: g++.exe debug build

### Cách 2: Build bằng terminal (Windows - MinGW)
Di chuyển vào thư mục initial_v1 và chạy:

C:/mingw64/bin/g++.exe -fdiagnostics-color=always -g -std=c++17 main.cpp dragon.cpp -o main.exe

Sau đó chạy:

./main.exe

### Cách 3: Build theo đề (Unix/Linux)

g++ -o main main.cpp dragon.cpp -I . -std=c++11
./main tnc_tc_01_input.txt

## Hướng dẫn test nhanh

1. Task 1:
- Mở main.cpp, bỏ comment các dòng gọi readFile với tnc_tc_01_input.txt ... tnc_tc_14_input.txt
- Build và chạy để đối chiếu mã lỗi trả về

2. Task 2/3/4/5:
- Sử dụng dữ liệu đã đọc vào từ readFile
- Tạo thêm bộ warrior/map test ngay trong main.cpp
- Gọi hàm cần test và đối chiếu output với đề bài