# SNDH to VGM Converter v2.0 - 发布说明

**发布日期**：2024年2月3日

## 🎉 重大更新

### 新增：STE DAC 到 YM2612 DAC 转换

这是一个革命性的功能更新！版本 2.0 解决了长期以来 Atari STE DAC 音频在 VGM 转换中丢失的问题。

**核心特性：**
- ✨ 使用 `--ym2612` 选项启用 STE DAC 转换
- ✨ 自动检测并报告 STE DAC 使用情况
- ✨ 精确的 8位音频格式转换
- ✨ 智能优化减小文件大小

## 📦 下载

### 二进制版本（推荐）

- **Windows (x64)**：`sndh2vgm-v2.0-win64.zip`
  - 包含预编译的 `sndh2vgm.exe`
  - 无需安装，解压即用

### 源代码版本

- **完整源码**：`sndh2vgm-v2.0-source.zip`
  - 包含所有源代码和依赖
  - 需要 CMake 和 C++11 编译器

## 🚀 快速开始

### 1. 下载并解压

```bash
# 解压到任意目录
unzip sndh2vgm-v2.0-win64.zip
cd sndh2vgm-v2.0
```

### 2. 运行转换

```bash
# 基本转换
bin\sndh2vgm.exe input.sndh output.vgm

# 启用 STE DAC 转换
bin\sndh2vgm.exe 2072.sndh output.vgm 1 2 --ym2612
```

### 3. 播放 VGM

使用 VGMPlay 或 foobar2000 播放生成的 VGM 文件。

## 📊 性能数据

### 测试文件：2072.sndh

| 指标 | v1.0 | v2.0 (--ym2612) |
|------|------|----------------|
| STE DAC 检测 | 76.58% | 76.58% |
| 处理方式 | ⚠️ 警告 | ✅ 转换 |
| 文件大小 | 580 KB | 15.3 MB |
| 音频完整性 | 部分 | 完整 |
| 转换时间 | ~3 分钟 | ~3 分钟 |

## 🔧 系统要求

### 运行要求
- **操作系统**：Windows 7/8/10/11 (64位)
- **内存**：最少 2 GB RAM
- **磁盘空间**：100 MB（不含输出文件）

### 编译要求（仅源码版本）
- **CMake**：3.15 或更高
- **编译器**：
  - Windows: MSVC 2015+ / MinGW-w64
  - Linux: GCC 5+ / Clang 3.8+
  - macOS: Xcode 8+

## 📖 文档

### 包含的文档

- **README.md** - 完整使用指南
- **docs/QUICKSTART.md** - 5分钟快速入门
- **docs/CHANGELOG.md** - 详细变更日志
- **docs/TECHNICAL.md** - 技术实现细节
- **LICENSE** - 许可证信息

### 在线资源

- **SNDH Archive**：http://sndh.atari.org/
- **VGM Format**：https://vgmrips.net/wiki/VGM_Specification
- **项目主页**：（待添加）

## 🎯 使用场景

### 场景 1：转换经典 Atari ST 音乐

```bash
# 转换不使用 STE DAC 的音乐
sndh2vgm.exe classic_music.sndh output.vgm
```

**适用于**：大多数早期 Atari ST 音乐（1985-1989）

### 场景 2：转换现代 Atari STE 音乐

```bash
# 转换使用 STE DAC 的音乐
sndh2vgm.exe modern_music.sndh output.vgm 1 2 --ym2612
```

**适用于**：使用 PCM 样本的现代音乐（1990+）

### 场景 3：批量转换

创建 `convert_all.bat`：
```batch
@echo off
for %%f in (*.sndh) do (
    sndh2vgm.exe "%%f" "%%~nf.vgm" 1 2 --ym2612
)
```

## ⚠️ 已知问题

### 1. 文件大小增加

**问题**：使用 `--ym2612` 时文件大小显著增加

**原因**：PCM 样本需要更多存储空间

**解决**：
- 减少循环次数
- 仅在需要时使用 `--ym2612`

### 2. 立体声混合

**问题**：STE DAC 立体声被混合为单声道

**状态**：已知限制，未来版本将支持双 YM2612 立体声

### 3. 播放器兼容性

**问题**：某些旧版播放器可能不支持 YM2149 + YM2612 组合

**解决**：使用最新版本的 VGMPlay 或 foobar2000

## 🐛 报告问题

如果遇到问题，请提供以下信息：

1. **版本信息**：运行 `sndh2vgm.exe` 查看版本
2. **输入文件**：SNDH 文件名和大小
3. **命令行**：完整的命令行参数
4. **错误信息**：完整的错误输出
5. **系统信息**：操作系统版本

## 🔄 从 v1.0 升级

### 兼容性

- ✅ **完全向后兼容**：v1.0 的所有功能在 v2.0 中正常工作
- ✅ **命令行兼容**：不使用 `--ym2612` 时行为与 v1.0 相同
- ✅ **输出兼容**：生成的 VGM 文件与 v1.0 格式兼容

### 升级步骤

1. 备份 v1.0 可执行文件（可选）
2. 下载 v2.0 并解压
3. 替换旧的 `sndh2vgm.exe`
4. 测试转换

### 新功能使用

```bash
# v1.0 命令（仍然有效）
sndh2vgm.exe input.sndh output.vgm

# v2.0 新功能
sndh2vgm.exe input.sndh output.vgm 1 2 --ym2612
```

## 📝 更新日志摘要

### 新增
- STE DAC 到 YM2612 DAC 转换
- `--ym2612` 命令行选项
- 自动 STE DAC 检测和报告
- YM2612 时钟配置

### 改进
- 优化 VGM 输出（跳过冗余样本）
- 改进错误信息和警告
- 更详细的转换统计

### 修复
- 无（v1.0 无已知 bug）

完整变更日志请参见 [CHANGELOG.md](docs/CHANGELOG.md)。

## 🙏 致谢

感谢以下项目和社区：

- **SNDH Archive** - 保存 Atari ST 音乐
- **VGM Community** - VGM 格式规范
- **libvgm** - VGM 格式参考实现
- **Atari ST Community** - 技术文档和支持
- **所有测试用户** - 反馈和建议

特别感谢 **Claude (Anthropic)** 在 v2.0 开发中提供的 AI 编程协助。

## 📧 联系方式

- **项目维护者**：Denjhang
- **反馈渠道**：（待添加）

---

**享受转换！** 🎵

如有任何问题，请参阅 [README.md](README.md) 或 [QUICKSTART.md](docs/QUICKSTART.md)。
