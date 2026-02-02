# 构建说明 (BUILD.md)

## 从源码编译 SNDH to VGM Converter v2.0

本文档说明如何从源代码编译 sndh2vgm。

## 📋 前置要求

### 必需工具

1. **CMake** 3.15 或更高
   - 下载：https://cmake.org/download/

2. **C++11 编译器**
   - Windows: MSVC 2015+ 或 MinGW-w64
   - Linux: GCC 5+ 或 Clang 3.8+
   - macOS: Xcode 8+

3. **Git**（可选，用于克隆仓库）
   - 下载：https://git-scm.com/

### 可选工具

- **Ninja** - 更快的构建系统
- **ccache** - 编译缓存加速

## 🔨 构建步骤

### Windows (MSVC)

#### 1. 打开 Visual Studio 命令提示符

```cmd
# 开始菜单 → Visual Studio → Developer Command Prompt
```

#### 2. 创建构建目录

```cmd
cd path\to\sndh-player-main
mkdir build
cd build
```

#### 3. 配置项目

```cmd
cmake .. -G "Visual Studio 16 2019" -A x64
```

或使用 Ninja（更快）：
```cmd
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release
```

#### 4. 编译

```cmd
# Visual Studio
cmake --build . --config Release

# Ninja
ninja
```

#### 5. 查找可执行文件

```cmd
# 输出位置：build\bin\sndh2vgm.exe
dir bin\sndh2vgm.exe
```

### Windows (MinGW-w64)

#### 1. 安装 MinGW-w64

下载：https://www.mingw-w64.org/

#### 2. 创建构建目录

```bash
cd /d/working/vscode-projects/modizer-libs/sndh-player-main
mkdir build
cd build
```

#### 3. 配置项目

```bash
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
```

#### 4. 编译

```bash
mingw32-make -j4
```

#### 5. 查找可执行文件

```bash
ls bin/sndh2vgm.exe
```

### Linux

#### 1. 安装依赖

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake git
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc-c++ cmake git
```

**Arch Linux:**
```bash
sudo pacman -S base-devel cmake git
```

#### 2. 创建构建目录

```bash
cd ~/sndh-player-main
mkdir build
cd build
```

#### 3. 配置项目

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
```

#### 4. 编译

```bash
make -j$(nproc)
```

#### 5. 查找可执行文件

```bash
ls bin/sndh2vgm
```

### macOS

#### 1. 安装 Xcode 命令行工具

```bash
xcode-select --install
```

#### 2. 安装 CMake

使用 Homebrew：
```bash
brew install cmake
```

#### 3. 创建构建目录

```bash
cd ~/sndh-player-main
mkdir build
cd build
```

#### 4. 配置项目

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
```

#### 5. 编译

```bash
make -j$(sysctl -n hw.ncpu)
```

#### 6. 查找可执行文件

```bash
ls bin/sndh2vgm
```

## 🎯 构建选项

### 构建类型

```bash
# Debug（调试版本，包含符号）
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Release（发布版本，优化）
cmake .. -DCMAKE_BUILD_TYPE=Release

# RelWithDebInfo（发布版本 + 调试符号）
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo

# MinSizeRel（最小体积）
cmake .. -DCMAKE_BUILD_TYPE=MinSizeRel
```

### 生成器选择

```bash
# Unix Makefiles（默认）
cmake .. -G "Unix Makefiles"

# Ninja（推荐，更快）
cmake .. -G Ninja

# Visual Studio 2019
cmake .. -G "Visual Studio 16 2019"

# Visual Studio 2022
cmake .. -G "Visual Studio 17 2022"
```

### 编译器选择

```bash
# GCC
cmake .. -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++

# Clang
cmake .. -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++

# 特定版本
cmake .. -DCMAKE_C_COMPILER=gcc-11 -DCMAKE_CXX_COMPILER=g++-11
```

### 安装路径

```bash
# 自定义安装路径
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local

# 安装
cmake --build . --target install
```

## 🧪 测试构建

### 运行测试

```bash
# 基本测试
./bin/sndh2vgm

# 转换测试
./bin/sndh2vgm ../2072.sndh test_output.vgm 1 2 --ym2612

# 验证输出
ls -lh test_output.vgm
```

### 预期输出

```
SNDH to VGM Converter v2.0
==========================

Input file:  ../2072.sndh
Output file: test_output.vgm
Subsong:     1
Loop count:  2
YM2612 DAC:  Enabled

...

*** STE DAC converted to YM2612 DAC ***
STE DAC samples converted: 6416299 / 8379000 (76.58%)

Conversion complete!
```

## 🐛 故障排除

### 问题 1：CMake 版本过低

**错误：**
```
CMake Error: CMake 3.15 or higher is required.
```

**解决：**
- 升级 CMake：https://cmake.org/download/
- 或使用系统包管理器更新

### 问题 2：找不到编译器

**错误：**
```
CMake Error: CMAKE_CXX_COMPILER not set
```

**解决：**
- Windows: 安装 Visual Studio 或 MinGW-w64
- Linux: `sudo apt-get install build-essential`
- macOS: `xcode-select --install`

### 问题 3：链接错误

**错误：**
```
undefined reference to `m68k_init'
```

**解决：**
- 清理构建目录：`rm -rf build && mkdir build`
- 重新配置：`cmake ..`
- 重新编译：`make`

### 问题 4：权限错误

**错误：**
```
Permission denied
```

**解决：**
- Linux/macOS: 使用 `sudo` 或更改目录权限
- Windows: 以管理员身份运行

## 📦 创建发布包

### Windows

```bash
# 编译 Release 版本
cmake --build . --config Release

# 创建目录结构
mkdir -p release/sndh2vgm-v2.0/{bin,docs,examples}

# 复制文件
cp bin/sndh2vgm.exe release/sndh2vgm-v2.0/bin/
cp -r ../docs/* release/sndh2vgm-v2.0/docs/
cp ../README.md release/sndh2vgm-v2.0/
cp ../LICENSE release/sndh2vgm-v2.0/

# 打包
cd release
zip -r sndh2vgm-v2.0-win64.zip sndh2vgm-v2.0/
```

### Linux

```bash
# 编译 Release 版本
cmake --build . --config Release

# 创建 tar.gz
tar czf sndh2vgm-v2.0-linux-x64.tar.gz \
    bin/sndh2vgm \
    ../README.md \
    ../LICENSE \
    ../docs/
```

## 🔧 高级构建

### 静态链接

```bash
# Linux
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_EXE_LINKER_FLAGS="-static"

# Windows (MinGW)
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_EXE_LINKER_FLAGS="-static-libgcc -static-libstdc++"
```

### 交叉编译

```bash
# Linux → Windows (MinGW)
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/mingw-w64.cmake

# macOS → Linux
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/linux-cross.cmake
```

### 优化选项

```bash
# 最大优化
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_CXX_FLAGS="-O3 -march=native"

# 链接时优化 (LTO)
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
```

## 📊 构建性能

### 典型构建时间

| 平台 | 编译器 | 时间 | 核心数 |
|------|--------|------|--------|
| Windows | MSVC 2019 | ~2 分钟 | 8 |
| Windows | MinGW-w64 | ~3 分钟 | 8 |
| Linux | GCC 11 | ~1.5 分钟 | 8 |
| macOS | Clang 13 | ~2 分钟 | 8 |

### 加速构建

1. **使用 Ninja**
   ```bash
   cmake .. -G Ninja
   ninja -j$(nproc)
   ```

2. **使用 ccache**
   ```bash
   cmake .. -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
   ```

3. **并行编译**
   ```bash
   make -j$(nproc)  # Linux/macOS
   cmake --build . --parallel 8  # 通用
   ```

## 📝 项目结构

```
sndh-player-main/
├── CMakeLists.txt          # 主 CMake 配置
├── AtariAudio/             # Atari ST 音频库
│   ├── AtariMachine.cpp
│   ├── ym2149c.cpp
│   ├── SteDac.cpp
│   └── external/
│       └── Musashi/        # 68000 模拟器
├── VgmWriter/              # VGM 写入器
│   ├── VgmWriter.cpp
│   └── VgmWriter.h
├── sndh2vgm/               # 主程序
│   └── main.cpp
└── build/                  # 构建目录（生成）
    └── bin/
        └── sndh2vgm.exe
```

## 🔗 相关资源

- **CMake 文档**：https://cmake.org/documentation/
- **C++ 编译器**：
  - MSVC: https://visualstudio.microsoft.com/
  - GCC: https://gcc.gnu.org/
  - Clang: https://clang.llvm.org/
- **Ninja**：https://ninja-build.org/

---

**最后更新**：2024-02-03

如有构建问题，请参考 [README.md](README.md) 或提交 Issue。
