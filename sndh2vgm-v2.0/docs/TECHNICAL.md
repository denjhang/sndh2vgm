# 技术文档

## SNDH to VGM Converter v2.0 - 技术实现细节

### 目录

1. [架构概述](#架构概述)
2. [STE DAC 到 YM2612 转换](#ste-dac-到-ym2612-转换)
3. [VGM 格式实现](#vgm-格式实现)
4. [优化策略](#优化策略)
5. [API 参考](#api-参考)

---

## 架构概述

### 组件结构

```
┌─────────────────────────────────────────────────┐
│                  sndh2vgm                       │
│              (命令行主程序)                      │
└────────────────┬────────────────────────────────┘
                 │
        ┌────────┴────────┐
        │                 │
┌───────▼──────┐  ┌──────▼────────┐
│  SndhFile    │  │  VgmWriter    │
│ (SNDH加载器) │  │ (VGM写入器)   │
└───────┬──────┘  └──────┬────────┘
        │                 │
┌───────▼──────────┐      │
│  AtariMachine    │      │
│ (Atari ST模拟)   │      │
└───────┬──────────┘      │
        │                 │
   ┌────┴────┐            │
   │         │            │
┌──▼───┐ ┌──▼────┐       │
│YM2149│ │SteDac │       │
│(PSG) │ │(DAC)  │       │
└──┬───┘ └──┬────┘       │
   │        │             │
   │  ┌─────▼─────────────▼──┐
   └─►│   VGM Commands       │
      │  (0xA0, 0x52, etc.)  │
      └──────────────────────┘
```

### 数据流

1. **加载阶段**
   ```
   SNDH文件 → SndhFile.Load() → 解压ICE → 解析标签 → 初始化68000
   ```

2. **渲染阶段**
   ```
   AudioRender() → 68000执行 → YM2149/SteDac → debugInfo → VgmWriter
   ```

3. **写入阶段**
   ```
   VgmWriter → 优化 → VGM命令 → 文件输出
   ```

---

## STE DAC 到 YM2612 转换

### 技术背景

#### Atari STE DAC
- **频率**：50,066 Hz（基础）
- **模式**：6.25 / 12.5 / 25 / 50 kHz
- **格式**：8位有符号 PCM
- **范围**：-128 到 +127
- **立体声**：支持（2字节/样本）

#### YM2612 DAC
- **频率**：7,670,454 Hz（时钟）
- **格式**：8位无符号 PCM
- **范围**：0x00 到 0xFF（以 0x80 为中心）
- **立体声**：不支持（单声道）

### 转换流程

#### 1. 检测 STE DAC

```cpp
// 在 main.cpp 中
uint8_t steDacLevel = (debugInfo >> 24) & 0xFF;
if (steDacLevel != 0) {
    steDacActiveCount++;
    // STE DAC 活动
}
```

**debugInfo 结构**（32位）：
```
Bits 0-7:   YM2149 Voice A
Bits 8-15:  YM2149 Voice B
Bits 16-23: YM2149 Voice C
Bits 24-31: STE DAC Level (有符号8位)
```

#### 2. 数据格式转换

```cpp
// STE DAC: 有符号8位 (-128 到 +127)
int8_t steDacSigned = (int8_t)steDacLevel;

// YM2612: 无符号8位 (0x00 到 0xFF，以 0x80 为中心)
uint8_t ym2612Unsigned = (uint8_t)(steDacSigned + 0x80);
```

**转换表**：
| STE DAC | 十进制 | YM2612 | 十进制 |
|---------|--------|--------|--------|
| 0x80    | -128   | 0x00   | 0      |
| 0xFF    | -1     | 0x7F   | 127    |
| 0x00    | 0      | 0x80   | 128    |
| 0x01    | 1      | 0x81   | 129    |
| 0x7F    | 127    | 0xFF   | 255    |

#### 3. 启用 YM2612 DAC

```cpp
// 首次检测到 STE DAC 时
if (!steDacDetected) {
    vgm.EnableYM2612Dac(true);  // 写入 0x52 0x2B 0x80
    steDacDetected = true;
}
```

**VGM 命令**：
```
0x52 0x2B 0x80  ; 启用 YM2612 DAC (bit 7 = 1)
```

#### 4. 写入 DAC 样本

```cpp
// 每个样本
vgm.WriteYM2612DacSample(ym2612Sample);
```

**VGM 命令**：
```
0x52 0x2A 0xXX  ; 写入 DAC 样本值
```

#### 5. 静音处理

```cpp
// STE DAC 不活动时
else if (steDacDetected && enableYM2612) {
    vgm.WriteYM2612DacSample(0x80);  // 静音
}
```

### 采样率处理

**无需重采样**：
- VGM 输出：44.1 kHz
- AtariMachine 渲染：44.1 kHz
- STE DAC 内部已处理采样率转换
- 直接 1:1 映射

**SteDac.cpp 内部处理**：
```cpp
m_innerClock += sDacFreq[m_regs[0x21] & 3];
while (m_innerClock >= m_hostReplayRate) {
    // 获取样本
    m_innerClock -= m_hostReplayRate;
}
```

### 立体声处理

**当前实现**（单声道混合）：
```cpp
// SteDac.cpp:169-170
int16_t level = FetchSample(atariRam, ramSize, m_samplePtr);
if (stereo)
    level += FetchSample(atariRam, ramSize, m_samplePtr + 1);
```

**未来实现**（双 YM2612 立体声）：
```cpp
// 伪代码
int16_t leftLevel = FetchSample(..., m_samplePtr);
int16_t rightLevel = FetchSample(..., m_samplePtr + 1);

vgm.WriteYM2612DacSample(0, leftSample);   // 芯片 0 = 左声道
vgm.WriteYM2612DacSample(1, rightSample);  // 芯片 1 = 右声道
```

---

## VGM 格式实现

### VGM 头部结构

```cpp
struct VGMHeader {
    uint32_t ident;           // 0x00: "Vgm " (0x56 0x67 0x6D 0x20)
    uint32_t eofOffset;       // 0x04: 文件结束偏移
    uint32_t version;         // 0x08: 0x00000161 (v1.61)
    // ... 其他字段 ...
    uint32_t ym2612Clock;     // 0x2C: 7670454 Hz
    // ... 其他字段 ...
    uint32_t ay8910Clock;     // 0x74: 2000000 Hz
    uint8_t  ay8910ChipType;  // 0x78: 0x10 (YM2149)
    // ... 其他字段 ...
};
```

### VGM 命令集

#### YM2149 命令

```
0xA0 rr dd  ; 写入 YM2149 寄存器
            ; rr = 寄存器编号 (0-13)
            ; dd = 数据值
```

#### YM2612 命令

```
0x52 rr dd  ; 写入 YM2612 端口 0
            ; rr = 寄存器编号
            ; dd = 数据值

0x53 rr dd  ; 写入 YM2612 端口 1
            ; rr = 寄存器编号
            ; dd = 数据值
```

**YM2612 DAC 寄存器**：
```
0x2A  ; DAC 数据寄存器
0x2B  ; DAC 控制寄存器 (bit 7 = 启用/禁用)
```

#### 等待命令

```
0x61 nn nn  ; 等待 n 个样本 (16位小端序)
0x62        ; 等待 735 个样本 (1/60 秒 @ 44.1kHz)
0x63        ; 等待 882 个样本 (1/50 秒 @ 44.1kHz)
```

#### 结束命令

```
0x66        ; 数据结束
```

### 命令优化

#### 1. 跳过冗余寄存器写入

```cpp
// YM2149
if (reg != 13 && m_lastRegs[reg] == value)
    return;  // 跳过

// YM2612 DAC
if (sample == m_lastYM2612DacValue)
    return;  // 跳过
```

**例外**：YM2149 寄存器 13（包络形状）总是写入，因为重写会重启包络。

#### 2. 等待命令优化

```cpp
// 优先使用短命令
while (remaining >= 882) {
    WriteCommand(0x63);  // 1 字节
    remaining -= 882;
}

// 剩余样本使用 0x61
if (remaining > 0) {
    WriteCommand16(0x61, remaining);  // 3 字节
}
```

---

## 优化策略

### 文件大小优化

#### 问题
启用 `--ym2612` 后，文件大小从 580 KB 增加到 15 MB（26倍）。

#### 原因
每个 DAC 样本需要 3 字节：
```
0x52 0x2A 0xXX  ; 3 字节/样本
```

44.1 kHz × 190 秒 = 8,379,000 样本
8,379,000 × 3 = 25 MB（理论最大值）

#### 优化措施

1. **跳过冗余样本**
   ```cpp
   if (sample == m_lastYM2612DacValue)
       return;  // 节省 3 字节
   ```

   效果：减少 ~40% 命令（取决于音频内容）

2. **静音检测**
   ```cpp
   if (steDacLevel == 0)
       WriteYM2612DacSample(0x80);  // 静音
   ```

   效果：避免写入噪音

3. **未来优化：PCM 流命令**
   ```
   0x67 0x66 tt ss ss ss ss  ; 数据块
   0x80-0x8F                 ; PCM 流播放
   ```

   潜在效果：减少 ~50% 文件大小

### 性能优化

#### CPU 使用
- 68000 模拟：~60% CPU
- YM2149 渲染：~20% CPU
- STE DAC 渲染：~10% CPU
- VGM 写入：~10% CPU

#### 内存使用
- SNDH 文件：~100 KB
- Atari RAM：512 KB
- VGM 缓冲：~1 MB
- 总计：~2 MB

---

## API 参考

### VgmWriter 类

#### 公共方法

```cpp
class VgmWriter {
public:
    // 打开 VGM 文件
    bool Open(const char* filename, uint32_t sampleRate = 44100);

    // 写入 YM2149 寄存器
    void WriteYM2149Register(uint8_t reg, uint8_t value);

    // 写入 YM2612 寄存器
    void WriteYM2612Register(uint8_t port, uint8_t reg, uint8_t value);

    // 写入 YM2612 DAC 样本（带优化）
    void WriteYM2612DacSample(uint8_t sample);

    // 启用/禁用 YM2612 DAC
    void EnableYM2612Dac(bool enable);

    // 通知已渲染样本数
    void WriteSamples(uint32_t sampleCount);

    // 设置循环点
    void SetLoopPoint();

    // 设置 GD3 标签
    void SetGD3Tags(const char* trackNameEn, ...);

    // 关闭文件
    void Close();
};
```

#### 使用示例

```cpp
VgmWriter vgm;
vgm.Open("output.vgm", 44100);

// 启用 YM2612 DAC
vgm.EnableYM2612Dac(true);

// 写入样本
for (int i = 0; i < sampleCount; i++) {
    uint8_t sample = GetDacSample();
    vgm.WriteYM2612DacSample(sample);
    vgm.WriteSamples(1);
}

// 设置循环点
vgm.SetLoopPoint();

vgm.Close();
```

### SndhFile 类

#### 公共方法

```cpp
class SndhFile {
public:
    // 加载 SNDH 文件
    bool Load(const uint8_t* data, int size, uint32_t sampleRate);

    // 获取子歌曲数量
    int GetSubsongCount() const;

    // 获取子歌曲信息
    bool GetSubsongInfo(int subsong, SubSongInfo& info);

    // 初始化子歌曲
    bool InitSubSong(int subsong);

    // 渲染音频
    void AudioRender(int16_t* buffer, int sampleCount, uint32_t* debugInfo);

    // Atari 机器实例
    AtariMachine m_atariMachine;
};
```

---

## 调试技巧

### 1. 查看 VGM 命令

```bash
hexdump -C output.vgm | grep "52 2a"  # 查找 YM2612 DAC 写入
```

### 2. 验证 VGM 头部

```python
import struct

with open('output.vgm', 'rb') as f:
    data = f.read(256)
    ym2612_clock = struct.unpack('<I', data[0x2C:0x30])[0]
    print(f'YM2612 Clock: {ym2612_clock} Hz')
```

### 3. 统计命令数

```bash
hexdump -C output.vgm | grep -c "52 2a"  # YM2612 DAC 命令数
hexdump -C output.vgm | grep -c "a0"     # YM2149 命令数
```

---

## 参考资料

### VGM 格式
- [VGM Specification](https://vgmrips.net/wiki/VGM_Specification)
- [libvgm](https://github.com/ValleyBell/libvgm)

### YM2612
- [YM2612 Datasheet](https://segaretro.org/images/b/b4/YM2612_Manual.pdf)
- [Genesis DAC](https://plutiedev.com/ym2612-dac)

### Atari ST
- [SNDH Format](http://sndh.atari.org/fileformat.php)
- [STE DAC](https://www.atari-wiki.com/index.php/STE_DMA_Sound)

---

**最后更新**：2024-02-03
