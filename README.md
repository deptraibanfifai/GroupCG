# GroupCG: Bắn bóng vào mục tiêu

Game C++17 dùng WinBGIm-64 (`graphics.h`) trên Windows 11, MSYS2 UCRT64. Không dùng SFML hoặc OpenGL.

## Thuật toán

- Bresenham vẽ các đoạn thẳng: mặt đất, bệ phóng, trụ bia.
- Midpoint vẽ các đường tròn: bóng, tâm bia, bệ phóng.
- Phương trình chuyển động parabol tính quỹ đạo và vị trí bóng theo thời gian.

Đường thẳng và đường tròn được tự tính thành các pixel trong `src/Algorithms.cpp`, rồi hiển thị bằng `putpixel`. BGI `bar` chỉ tô nền; không dùng `line()` hoặc `circle()` của BGI thay cho thuật toán.

## Cây thư mục

```text
GroupCG/
├── CMakeLists.txt
├── .gitignore
├── README.md
├── include/
│   ├── Algorithms.hpp
│   └── Game.hpp
├── src/
│   ├── Algorithms.cpp
│   ├── Game.cpp
│   └── main.cpp
└── tests/
    └── AlgorithmsTest.cpp
```

## Build trong Windows PowerShell

Mở PowerShell tại thư mục `GroupCG`. Cần CMake, GCC và `mingw32-make.exe` của MSYS2 UCRT64; thư viện đã ở `C:\msys64\ucrt64\lib\libbgi.a` và header ở `C:\msys64\ucrt64\include\graphics.h`. Kiểm tra trước:

```powershell
Test-Path C:\msys64\ucrt64\bin\mingw32-make.exe
```

Nếu nhận `False`, mở **MSYS2 UCRT64** và cài `pacman -S --needed mingw-w64-ucrt-x86_64-make`, hoặc dùng cách biên dịch trực tiếp ở dưới. Nếu nhận `True`, xóa thư mục `build` cấu hình dở và chạy:

```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_MAKE_PROGRAM="C:/msys64/ucrt64/bin/mingw32-make.exe" -DCMAKE_C_COMPILER="C:/msys64/ucrt64/bin/gcc.exe" -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe" -DBGI_INCLUDE_DIR="C:/msys64/ucrt64/include" -DBGI_LIBRARY="C:/msys64/ucrt64/lib/libbgi.a"
cmake --build build
./build/GroupCG.exe
ctest --test-dir build --output-on-failure
```

Chỉ chạy build, game và ctest khi lệnh cấu hình CMake đã hoàn tất. Nếu chưa có CMake trong `PATH`, dùng `C:\msys64\ucrt64\bin\cmake.exe` thay `cmake`; tương tự dùng `C:\msys64\ucrt64\bin\ctest.exe`. Khi đổi generator hoặc đường dẫn make, xóa thư mục `build` trước khi cấu hình lại.

Không dùng CMake, có thể biên dịch trực tiếp:

```powershell
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 -Iinclude src/main.cpp src/Game.cpp src/Algorithms.cpp -o GroupCG.exe -lbgi -lgdiplus -lcomdlg32 -lgdi32 -luuid -loleaut32 -lole32
./GroupCG.exe
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 -Iinclude tests/AlgorithmsTest.cpp src/Algorithms.cpp -o algorithm_tests.exe
./algorithm_tests.exe
```

Trong VS Code, mở folder `GroupCG`, chọn terminal PowerShell rồi chạy các lệnh trên. Nếu Windows thiếu DLL lúc khởi động, thêm `C:\msys64\ucrt64\bin` vào `PATH` của terminal đó.

## Điều khiển

| Phím | Chức năng |
|---|---|
| ↑ / ↓ | Tăng / giảm góc (10–80 độ) |
| → / ← | Tăng / giảm lực |
| Space | Bắn |
| R | Chơi lại |
| Esc | Thoát |

WinBGIm đọc phím mũi tên qua hai mã liên tiếp (`0` hoặc `224`, rồi mã quét), xử lý trong `Game::handleInput`.
Game bật bộ đệm kép qua `initwindow(..., true)` và gọi `swapbuffers()` sau khi vẽ xong mỗi khung hình để tránh nhấp nháy.

## Kế hoạch nhóm

1. Chạy và kiểm tra các phím, quỹ đạo, va chạm trên máy Windows.
2. Giải thích từng thuật toán khi trình diễn: pixel đường thẳng, pixel đường tròn, tọa độ bóng theo thời gian.
3. Nếu còn thời gian, thêm điểm số hoặc nhiều mức độ khó.

Ba người có thể chia: thuật toán vẽ; chuyển động và luật chơi; giao diện, tích hợp và kiểm thử.
