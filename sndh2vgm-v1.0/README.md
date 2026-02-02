# SNDH to VGM Converter

A high-quality converter that transforms Atari ST SNDH/SND music files into VGM (Video Game Music) format with accurate YM2149 register logging and proper loop point support.

## Features

- ✅ **Sample-accurate conversion** - Captures all YM2149 register writes with precise timing
- ✅ **Automatic loop detection** - Uses SNDH TIME tag to set proper loop points
- ✅ **Default 2-loop rendering** - Ensures reliable VGM playback with valid loop points
- ✅ **GD3 tag support** - Preserves metadata (title, author, year, system)
- ✅ **Multi-subsong support** - Convert any subsong from SNDH files
- ✅ **Configurable loop count** - Render 1-10 loops as needed
- ✅ **STE DAC detection** - Warns when PCM samples are used (not supported in VGM)
- ✅ **Batch conversion** - Process entire directories efficiently

## Quick Start

### Basic Usage

```bash
# Convert with default settings (2 loops)
sndh2vgm input.snd output.vgm

# Convert specific subsong
sndh2vgm input.snd output.vgm 2

# Convert with 3 loops
sndh2vgm input.snd output.vgm 1 3
```

## Technical Details

### VGM Format Specifications

- **Format Version**: VGM 1.61
- **Chip**: YM2149 (AY-3-8910 compatible)
- **Clock Rate**: 2,000,000 Hz (2 MHz)
- **Sample Rate**: 44,100 Hz
- **System Rate**: 50 Hz (PAL Atari ST)

### Loop Point Mechanism

1. **SNDH TIME Tag**: Reads natural loop duration from metadata
2. **Loop Point Placement**: Sets at end of first complete loop
3. **Multiple Loops**: Renders 2 loops by default (VGM requirement)
4. **Infinite Playback**: VGM players loop infinitely from loop point

## Credits

- **Original SNDH Player**: Arnaud Carré (Leonard/Oxygene)
- **Converter**: Claude (Anthropic) & Denjhang, 2025
- **Components**: Musashi 68000 emulator, ICE depacker

## Version 1.0 (2025-02-03)

Successfully converted 147 Tao SNDH collection files totaling 449.4 MB.
