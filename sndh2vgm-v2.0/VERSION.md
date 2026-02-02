# 版本信息

## SNDH to VGM Converter

**版本**：2.0.0
**发布日期**：2024-02-03
**构建日期**：2024-02-03

## 版本历史

### v2.0.0 (2024-02-03)
- **重大更新**：添加 STE DAC 到 YM2612 DAC 转换支持
- **新增**：`--ym2612` 命令行选项
- **新增**：自动 STE DAC 检测和报告
- **新增**：YM2612 时钟配置
- **改进**：优化 VGM 输出（跳过冗余样本）
- **文档**：完整的中文文档

### v1.0.0 (2024-01-XX)
- **初始版本**：基本 SNDH 到 VGM 转换
- **支持**：YM2149 (AY-3-8910) 芯片
- **支持**：多子歌曲
- **支持**：循环点设置
- **支持**：GD3 标签

## 系统信息

**编译器**：MSVC 2019 / MinGW-w64
**目标平台**：Windows x64
**C++ 标准**：C++11
**CMake 版本**：3.15+

## 依赖组件

### Musashi
- **版本**：4.10
- **用途**：Motorola 68000 CPU 模拟
- **许可证**：MIT-like

### ICE Depacker
- **版本**：2.4
- **用途**：ICE 压缩文件解压
- **许可证**：Public Domain

### Atari ST Audio Emulation
- **组件**：YM2149, STE DAC, MFP 68901
- **许可证**：Various open source

## 文件信息

**可执行文件**：sndh2vgm.exe
**文件大小**：~900 KB
**架构**：x86-64

**发布包**：sndh2vgm-v2.0.tar.gz
**包大小**：3.8 MB
**包含**：源代码、可执行文件、文档、示例

## 校验和

### MD5
```
# 待生成
```

### SHA256
```
# 待生成
```

## 支持的格式

### 输入格式
- SNDH (Atari ST Music)
- SND (Legacy format)
- ICE compressed files

### 输出格式
- VGM 1.61 (Video Game Music)

### 支持的芯片
- YM2149 (AY-3-8910)
- YM2612 (Genesis/Mega Drive) - v2.0 新增

## 技术规格

### 音频
- **采样率**：44,100 Hz
- **位深度**：16-bit (内部), 8-bit (DAC)
- **声道**：单声道（当前）

### VGM
- **版本**：1.61
- **YM2149 时钟**：2,000,000 Hz
- **YM2612 时钟**：7,670,454 Hz
- **帧率**：50 Hz (PAL)

## 性能指标

### 转换速度
- **典型**：~1x 实时（3分钟歌曲 ~3分钟转换）
- **CPU 使用**：~60-80%（单核）
- **内存使用**：~2 MB

### 文件大小
- **YM2149 only**：~200-600 KB / 3分钟
- **YM2149 + YM2612**：~1-15 MB / 3分钟

## 兼容性

### 操作系统
- ✅ Windows 7/8/10/11 (64-bit)
- ⚠️ Linux (需要从源码编译)
- ⚠️ macOS (需要从源码编译)

### VGM 播放器
- ✅ VGMPlay (推荐)
- ✅ foobar2000 + vgm plugin
- ✅ Winamp + in_vgm plugin
- ⚠️ 旧版播放器可能不支持 YM2149 + YM2612

## 许可证

**主程序**：MIT License
**第三方组件**：各自许可证（见 LICENSE 文件）

## 联系方式

**项目维护者**：Denjhang
**AI 协助**：Claude (Anthropic)
**项目主页**：（待添加）
**问题反馈**：（待添加）

---

**版本字符串**：`SNDH to VGM Converter v2.0.0 (2024-02-03)`
**构建标识**：`sndh2vgm-v2.0.0-win64-release`

---

© 2024 Denjhang. All rights reserved.
