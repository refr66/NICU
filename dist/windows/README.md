# NICU 重症监护系统 — Windows 发行版

## 系统要求
- Windows 7+
- Visual Studio 2015+ (MSVC)
- Qt 5.10.0+ (MSVC 版本)
- QWT 6.2.0+ (编译安装到 Qt 目录)

## QWT 安装
1. 下载 qwt-6.2.0: https://sourceforge.net/projects/qwt/files/qwt/
2. 解压到 Qt 安装目录（如 `C:\Qt\Qt5.10.0\`）
3. 用 Qt Creator 打开 `qwt.pro`，构建
4. 将编译产物 `.dll` 和 `.a` 复制到 Qt 对应目录
5. 将 `src/` 下全部头文件复制到 `include/qwt/`

## 构建
双击 `build.bat`，或在命令行:
```cmd
mkdir build && cd build
qmake ..\src\NICU.pro
nmake
```

## 运行
```cmd
cd build
release\NICU.exe
```

## 文件说明
- `src/` — 完整源代码
- `build.bat` — 一键构建脚本
- 需要 VSPD 虚拟串口工具模拟数据传输
