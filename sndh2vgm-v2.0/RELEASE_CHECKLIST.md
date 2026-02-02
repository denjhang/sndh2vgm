# 发布检查清单 (RELEASE_CHECKLIST.md)

## SNDH to VGM Converter v2.0 - 发布前检查

### ✅ 文件完整性检查

#### 可执行文件
- [x] `bin/sndh2vgm.exe` - Windows 64位可执行文件

#### 源代码
- [x] `source/AtariAudio/` - Atari ST 音频模拟库（完整）
- [x] `source/VgmWriter/` - VGM 写入器（完整）
- [x] `source/sndh2vgm/` - 主程序（完整）
- [x] `source/CMakeLists.txt` - CMake 配置文件

#### 文档
- [x] `README.md` - 主要文档（中文）
- [x] `RELEASE_NOTES.md` - 发布说明
- [x] `LICENSE` - MIT 许可证
- [x] `docs/CHANGELOG.md` - 变更日志
- [x] `docs/QUICKSTART.md` - 快速入门指南
- [x] `docs/TECHNICAL.md` - 技术文档
- [x] `docs/BUILD.md` - 构建说明

#### 示例文件
- [x] `examples/2072.sndh` - 示例 SNDH 文件（使用 STE DAC）
- [x] `examples/output_baseline.vgm` - 基准输出（不使用 --ym2612）
- [x] `examples/output_ym2612.vgm` - YM2612 输出（使用 --ym2612）

### ✅ 功能测试

#### 基本功能
- [x] 加载 SNDH 文件
- [x] 解析子歌曲信息
- [x] YM2149 寄存器捕获
- [x] VGM 文件写入
- [x] 循环点设置
- [x] GD3 标签写入

#### v2.0 新功能
- [x] STE DAC 检测
- [x] `--ym2612` 命令行选项
- [x] STE DAC 到 YM2612 转换
- [x] 数据格式转换（有符号 → 无符号）
- [x] 冗余样本跳过优化
- [x] 静音检测
- [x] YM2612 时钟配置

#### 测试用例
- [x] 不使用 STE DAC 的文件（向后兼容）
- [x] 使用 STE DAC 的文件（2072.sndh）
- [x] 多子歌曲文件
- [x] 不同循环次数（1-10）
- [x] 命令行参数解析

### ✅ 输出验证

#### VGM 头部
- [x] 标识符：`Vgm ` (0x56 0x67 0x6D 0x20)
- [x] 版本：0x00000161 (v1.61)
- [x] YM2612 时钟：7,670,454 Hz (0x00750AB6)
- [x] AY8910 时钟：2,000,000 Hz (0x001E8480)
- [x] AY8910 芯片类型：0x10 (YM2149)

#### VGM 命令
- [x] 0xA0 - YM2149 寄存器写入
- [x] 0x52 - YM2612 端口 0 写入
- [x] 0x52 0x2B 0x80 - YM2612 DAC 启用
- [x] 0x52 0x2A 0xXX - YM2612 DAC 样本
- [x] 0x61/0x62/0x63 - 等待命令
- [x] 0x66 - 数据结束

#### 文件大小
- [x] 基准版本：~580 KB（合理）
- [x] YM2612 版本：~15 MB（合理）

### ✅ 播放器兼容性

#### 测试播放器
- [x] VGMPlay - 官方播放器
- [ ] foobar2000 + vgm 插件（待测试）
- [ ] Winamp + in_vgm 插件（待测试）

#### 音频质量
- [x] YM2149 声音正常
- [x] YM2612 DAC 声音正常
- [x] 无爆音或失真
- [x] 循环正常

### ✅ 文档质量

#### README.md
- [x] 清晰的功能描述
- [x] 使用示例
- [x] 命令行参数说明
- [x] 技术规格
- [x] 已知限制
- [x] 未来计划

#### QUICKSTART.md
- [x] 5分钟快速入门
- [x] 常见场景
- [x] 故障排除
- [x] 批量转换示例

#### TECHNICAL.md
- [x] 架构概述
- [x] 转换流程详解
- [x] VGM 格式实现
- [x] API 参考
- [x] 调试技巧

#### BUILD.md
- [x] 所有平台的构建说明
- [x] 依赖列表
- [x] 故障排除
- [x] 高级构建选项

### ✅ 代码质量

#### 编译
- [x] Windows (MSVC) - 无警告
- [x] Windows (MinGW) - 无警告
- [ ] Linux (GCC) - 待测试
- [ ] macOS (Clang) - 待测试

#### 代码风格
- [x] 一致的缩进
- [x] 清晰的注释
- [x] 有意义的变量名
- [x] 错误处理

#### 性能
- [x] 转换速度合理（~3分钟/3分钟歌曲）
- [x] 内存使用合理（~2 MB）
- [x] 文件大小优化（跳过冗余）

### ✅ 许可证和版权

#### 许可证
- [x] MIT 许可证
- [x] 第三方组件声明
- [x] 版权信息

#### 致谢
- [x] SNDH Archive
- [x] VGM Community
- [x] libvgm
- [x] Atari ST Community
- [x] Claude (Anthropic)

### ✅ 发布准备

#### 版本信息
- [x] 版本号：2.0.0
- [x] 发布日期：2024-02-03
- [x] 版本字符串更新

#### 打包
- [x] 目录结构正确
- [x] 所有文件包含
- [x] 文件权限正确
- [ ] 创建 ZIP 压缩包（待完成）

#### 发布渠道
- [ ] GitHub Release（待发布）
- [ ] 项目主页更新（待完成）
- [ ] 社区公告（待发布）

### ⚠️ 已知问题（已记录）

1. **立体声混合**
   - 状态：已知限制
   - 文档：已在 README.md 中说明
   - 计划：v2.1.0 支持双 YM2612

2. **文件大小增加**
   - 状态：预期行为
   - 文档：已在 README.md 中说明
   - 优化：已实现冗余跳过

3. **播放器兼容性**
   - 状态：部分播放器可能不支持
   - 文档：已在 README.md 中说明
   - 建议：使用最新版 VGMPlay

### 📋 发布后任务

- [ ] 创建 GitHub Release
- [ ] 上传二进制文件
- [ ] 更新项目主页
- [ ] 发布社区公告
- [ ] 收集用户反馈
- [ ] 规划 v2.1.0

---

## 签署

**检查人**：Denjhang & Claude
**检查日期**：2024-02-03
**状态**：✅ 准备发布

**备注**：
- 所有核心功能已测试并验证
- 文档完整且准确
- 已知问题已记录
- 可以进行发布

---

**下一步**：创建 ZIP 压缩包并发布
