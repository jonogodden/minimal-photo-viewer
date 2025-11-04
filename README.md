## Building from Source

### Prerequisites
- Qt 6.10.0 or later with MSVC support
- CMake 3.16+
- Visual Studio 2022 (or MinGW)

### Build Instructions
1. Clone the repository:
```bash
   git clone https://github.com/jonogodden/MinimalPhotoViewer.git
   cd MinimalPhotoViewer
```

2. Update `CMakeLists.txt` with your Qt path:
```cmake
   set(CMAKE_PREFIX_PATH "C:/Qt/6.10.0/msvc2022_64")
```

3. Build:
```bash
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
```

4. Deploy Qt DLLs:
```bash
   cd build/Release
   C:/Qt/6.10.0/msvc2022_64/bin/windeployqt.exe MinimalPhotoViewer.exe
```

5. Run `MinimalPhotoViewer.exe`