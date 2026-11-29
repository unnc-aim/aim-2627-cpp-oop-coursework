# 项目运行说明

## 环境
Windows 11, MSYS2 UCRT64, GCC 15.2.0, CMake 3.16+

## 编译方法
在项目根目录下运行：
cmake -B build
cmake --build build

## 运行与测试
- 核心测试: ./build/public_tests.exe (预期输出: PUBLIC 2/2)
- 本地演示: ./build/core_demo.exe
- Debug修复: ./build/debug_task.exe (预期输出: S1 no 5 yes 0)
