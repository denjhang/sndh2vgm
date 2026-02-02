# 快速入门指南

## 5分钟上手 SNDH to VGM Converter v2.0

### 步骤 1：准备文件

确保你有：
- ✅ `sndh2vgm.exe`（在 `bin/` 目录）
- ✅ SNDH 音乐文件（例如 `2072.sndh`）

### 步骤 2：基本转换

打开命令行，运行：

```bash
sndh2vgm.exe input.sndh output.vgm
```

**示例：**
```bash
sndh2vgm.exe 2072.sndh my_music.vgm
```

### 步骤 3：检查输出

程序会显示：
- ✅ 歌曲信息（标题、作者、年份）
- ✅ 转换进度
- ⚠️ STE DAC 检测警告（如果有）

### 步骤 4：处理 STE DAC

如果看到 **"WARNING: STE DAC detected!"**，使用 `--ym2612` 选项：

```bash
sndh2vgm.exe 2072.sndh my_music.vgm 1 2 --ym2612
```

这会将 STE DAC 音频转换为 YM2612 DAC，保留完整音频！

## 常见场景

### 场景 1：转换单个文件

```bash
# 最简单的用法
sndh2vgm.exe music.sndh output.vgm
```

### 场景 2：选择子歌曲

```bash
# 转换第 3 首子歌曲
sndh2vgm.exe music.sndh output.vgm 3
```

### 场景 3：自定义循环次数

```bash
# 渲染 5 次循环
sndh2vgm.exe music.sndh output.vgm 1 5
```

### 场景 4：完整参数

```bash
# 子歌曲 2，3 次循环，启用 YM2612
sndh2vgm.exe music.sndh output.vgm 2 3 --ym2612
```

## 播放 VGM 文件

### Windows

1. **VGMPlay**（推荐）
   - 下载：https://vgmrips.net/wiki/VGMPlay
   - 运行：`vgmplay.exe output.vgm`

2. **foobar2000 + vgm 插件**
   - 下载 foobar2000：https://www.foobar2000.org/
   - 安装 vgm 插件
   - 直接打开 VGM 文件

### 在线播放

访问 https://vgmrips.net/ 上传并播放

## 故障排除

### 问题 1：找不到文件

**错误：** `Error: Cannot open file 'xxx.sndh'`

**解决：**
- 检查文件路径是否正确
- 使用绝对路径或相对路径
- 确保文件存在

### 问题 2：STE DAC 音频丢失

**症状：** 转换后音乐听起来不完整

**解决：**
- 使用 `--ym2612` 选项重新转换
- 检查是否有 STE DAC 警告

### 问题 3：文件太大

**症状：** 输出文件 > 20 MB

**原因：** 使用了 `--ym2612`，包含大量 PCM 样本

**解决：**
- 这是正常的！PCM 样本需要更多空间
- 减少循环次数：`sndh2vgm.exe music.sndh output.vgm 1 1 --ym2612`

### 问题 4：播放器不支持

**症状：** VGM 文件无法播放或只有部分声音

**解决：**
- 使用最新版本的 VGMPlay
- 确保播放器支持 YM2149 + YM2612 组合

## 高级技巧

### 批量转换

创建批处理脚本 `convert_all.bat`：

```batch
@echo off
for %%f in (*.sndh) do (
    echo Converting %%f...
    sndh2vgm.exe "%%f" "%%~nf.vgm" 1 2 --ym2612
)
echo Done!
pause
```

### 检查 VGM 信息

使用十六进制编辑器查看 VGM 头部：

```bash
# 使用 hexdump（Linux/Mac）
hexdump -C output.vgm | head -n 20

# 使用 HxD（Windows）
# 打开 output.vgm，查看前 256 字节
```

关键偏移：
- `0x2C`：YM2612 时钟（应为 `0x00750AB6` = 7,670,454 Hz）
- `0x74`：AY8910 时钟（应为 `0x001E8480` = 2,000,000 Hz）

## 获取帮助

运行不带参数查看帮助：

```bash
sndh2vgm.exe
```

输出：
```
SNDH to VGM Converter v2.0
==========================

Usage: sndh2vgm <input.snd> <output.vgm> [subsong] [loops] [--ym2612]

Arguments:
  input.snd   - Input SNDH/SND file
  output.vgm  - Output VGM file
  subsong     - Subsong number (default: 1)
  loops       - Number of loops to render (default: 2, max: 10)
  --ym2612    - Convert STE DAC to YM2612 DAC (experimental)
...
```

## 下一步

- 📖 阅读完整 [README.md](../README.md)
- 📝 查看 [CHANGELOG.md](CHANGELOG.md) 了解新功能
- 🎵 尝试转换 `examples/` 目录中的示例文件
- 🔧 从源码编译（参见 README.md）

---

**祝你转换愉快！** 🎉
