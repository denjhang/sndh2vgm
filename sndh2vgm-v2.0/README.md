# SNDH to VGM Converter v2.0

将 Atari ST SNDH 音乐文件转换为 VGM (Video Game Music) 格式的命令行工具。

## 🎉 版本 2.0 新特性

### ✨ STE DAC 到 YM2612 DAC 转换支持

版本 2.0 引入了革命性的新功能：**将 Atari STE DAC 音频转换为 YM2612 DAC**！

- **保留 PCM 样本**：以前会丢失的 STE DAC 音频现在可以转换为 YM2612 DAC 格式
- **自动检测**：自动检测 SNDH 文件中的 STE DAC 使用情况
- **高质量转换**：8位有符号到8位无符号的精确转换
- **优化输出**：智能跳过冗余样本写入，减小文件大小

## 📋 功能特性

- ✅ 支持 SNDH/SND 文件格式
- ✅ YM2149 (AY-3-8910) 芯片完整支持
- ✅ **新增** STE DAC 到 YM2612 DAC 转换
- ✅ 多子歌曲支持
- ✅ 自动循环点设置
- ✅ GD3 标签支持（元数据）
- ✅ 优化的 VGM 输出（跳过冗余寄存器写入）

## 🚀 快速开始

### 基本用法

```bash
# 转换 SNDH 文件（不包含 STE DAC）
sndh2vgm input.sndh output.vgm

# 转换带 STE DAC 的 SNDH 文件（推荐使用 --ym2612）
sndh2vgm 2072.sndh output.vgm 1 2 --ym2612
```

### 命令行参数

```
sndh2vgm <input.snd> <output.vgm> [subsong] [loops] [--ym2612]

参数：
  input.snd   - 输入 SNDH/SND 文件
  output.vgm  - 输出 VGM 文件
  subsong     - 子歌曲编号（默认：1）
  loops       - 循环次数（默认：2，最大：10）
  --ym2612    - 将 STE DAC 转换为 YM2612 DAC（实验性功能）
```

## 📖 详细说明

### STE DAC 转换

Atari STE 的 DAC（数字模拟转换器）用于播放 PCM 样本。传统的 VGM 格式不支持 Atari STE DAC，导致这些音频在转换时丢失。

版本 2.0 通过将 STE DAC 映射到 YM2612 DAC 解决了这个问题：

#### 技术细节

- **采样率**：44.1 kHz（VGM 标准）
- **数据格式转换**：
  - STE DAC：8位有符号 PCM（-128 到 +127）
  - YM2612 DAC：8位无符号 PCM（0x00 到 0xFF，以 0x80 为中心）
  - 转换公式：`ym2612_value = (int8_t)ste_value + 0x80`
- **立体声处理**：当前实现将立体声混合为单声道
- **优化**：跳过重复的样本值，减小文件大小

#### 使用示例

```bash
# 示例 1：转换不使用 STE DAC 的文件
sndh2vgm alive_8-quest.snd output.vgm
# 输出：580 KB，仅 YM2149

# 示例 2：转换使用 STE DAC 的文件（不启用转换）
sndh2vgm 2072.sndh output.vgm
# 警告：检测到 STE DAC，但未转换（音频丢失）

# 示例 3：转换使用 STE DAC 的文件（启用转换）
sndh2vgm 2072.sndh output.vgm 1 2 --ym2612
# 成功：STE DAC 转换为 YM2612 DAC（音频保留）
# 输出：~15 MB（包含 PCM 样本）
```

### 循环行为

- 循环点始终设置在 SNDH 的 TIME 标签持续时间
- 默认渲染 2 次循环以确保可靠播放
- VGM 播放器可以从循环点无限循环

### 支持的播放器

转换后的 VGM 文件可在以下播放器中播放：

- **VGMPlay** - 官方 VGM 播放器
- **foobar2000** + vgm 插件
- **Winamp** + in_vgm 插件
- **在线播放器**：vgmrips.net

## 📊 转换结果对比

使用 2072.sndh（76.58% 使用 STE DAC）作为测试：

| 指标 | 不使用 --ym2612 | 使用 --ym2612 |
|------|----------------|--------------|
| STE DAC 处理 | ⚠️ 警告丢失 | ✅ 转换为 YM2612 |
| 文件大小 | 580.5 KB | 15.3 MB |
| VGM 命令数 | 199,841 | 5,219,742 |
| 音频完整性 | 部分（仅 YM2149） | 完整（YM2149 + DAC） |

## 🔧 从源码编译

### 依赖

- CMake 3.15+
- C++11 编译器（GCC、Clang 或 MSVC）

### 编译步骤

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake ..

# 编译
cmake --build . --config Release

# 可执行文件位于 build/bin/sndh2vgm.exe
```

## 📁 项目结构

```
sndh2vgm-v2.0/
├── bin/
│   └── sndh2vgm.exe          # 可执行文件
├── source/
│   ├── AtariAudio/           # Atari ST 音频模拟库
│   │   ├── AtariMachine.cpp  # Atari ST 机器模拟
│   │   ├── ym2149c.cpp       # YM2149 芯片模拟
│   │   ├── SteDac.cpp        # STE DAC 模拟
│   │   ├── Mk68901.cpp       # MFP 定时器
│   │   ├── SndhFile.cpp      # SNDH 文件加载器
│   │   └── external/         # 外部依赖
│   │       ├── Musashi/      # Motorola 68000 CPU 模拟器
│   │       └── ice_24.c      # ICE 解压缩
│   ├── VgmWriter/            # VGM 文件写入器
│   │   ├── VgmWriter.cpp     # VGM 格式实现
│   │   └── VgmWriter.h       # VGM 头文件
│   ├── sndh2vgm/             # 主程序
│   │   └── main.cpp          # 命令行界面
│   └── CMakeLists.txt        # CMake 配置
├── examples/
│   ├── 2072.sndh             # 示例 SNDH 文件（使用 STE DAC）
│   ├── output_baseline.vgm   # 不使用 --ym2612 的输出
│   └── output_ym2612.vgm     # 使用 --ym2612 的输出
├── docs/
│   └── CHANGELOG.md          # 变更日志
└── README.md                 # 本文件
```

## 🐛 已知限制

1. **立体声支持**：当前实现将 STE DAC 立体声混合为单声道
   - 未来版本可能支持双 YM2612 立体声输出
2. **文件大小**：启用 --ym2612 时，文件大小会显著增加
   - 3分钟歌曲约 1-15 MB（取决于 STE DAC 使用情况）
3. **播放器兼容性**：某些旧版 VGM 播放器可能不支持 YM2149 + YM2612 组合
   - 推荐使用最新版本的 VGMPlay 或 foobar2000

## 🔮 未来计划

- [ ] 双 YM2612 立体声支持（保留立体声信息）
- [ ] PCM 流命令（0x80-0x8F）优化
- [ ] 自动音量平衡
- [ ] GUI 界面
- [ ] 批量转换支持

## 📝 技术参考

### VGM 格式规范

- **版本**：1.61
- **YM2149 时钟**：2,000,000 Hz
- **YM2612 时钟**：7,670,454 Hz（Genesis/Mega Drive 标准）
- **采样率**：44,100 Hz

### YM2612 DAC 寄存器

- **0x2A**：DAC 数据寄存器（8位 PCM）
- **0x2B**：DAC 控制寄存器（bit 7 = 启用/禁用）

### VGM 命令

- **0xA0**：YM2149 寄存器写入
- **0x52**：YM2612 端口 0 寄存器写入
- **0x53**：YM2612 端口 1 寄存器写入
- **0x61**：等待 n 个样本
- **0x62**：等待 735 个样本（1/60 秒）
- **0x63**：等待 882 个样本（1/50 秒）
- **0x66**：数据结束

## 👥 贡献者

- **Denjhang** - 项目维护者
- **Claude (Anthropic)** - AI 编程助手

## 📄 许可证

本项目基于原始 SNDH 播放器代码开发。

## 🔗 相关链接

- **SNDH Archive**：http://sndh.atari.org/
- **VGM Format**：https://vgmrips.net/wiki/VGM_Specification
- **libvgm**：https://github.com/ValleyBell/libvgm

## 💬 反馈与支持

如有问题或建议，请通过以下方式联系：

- 提交 Issue
- 发送邮件
- 参与讨论

---

**版本 2.0** - 2024年2月 - 添加 STE DAC 到 YM2612 DAC 转换支持
