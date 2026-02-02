/*--------------------------------------------------------------------
	VGM Writer
	Writes VGM (Video Game Music) format files
	For SNDH to VGM conversion
--------------------------------------------------------------------*/
#pragma once

#include <stdint.h>
#include <stdio.h>

class VgmWriter
{
public:
	VgmWriter();
	~VgmWriter();

	bool	Open(const char* filename, uint32_t sampleRate = 44100);
	void	WriteYM2149Register(uint8_t reg, uint8_t value);
	void	WriteYM2612Register(uint8_t port, uint8_t reg, uint8_t value);
	void	WriteYM2612DacSample(uint8_t sample);
	void	EnableYM2612Dac(bool enable);
	void	WriteSamples(uint32_t sampleCount);
	void	NotifySampleRendered();  // Call this for each sample rendered
	void	SetLoopPoint();  // Mark current position as loop point
	void	SetGD3Tags(const char* trackNameEn, const char* trackNameJp,
	                   const char* gameNameEn, const char* gameNameJp,
	                   const char* systemNameEn, const char* systemNameJp,
	                   const char* authorEn, const char* authorJp,
	                   const char* releaseDate, const char* creator, const char* notes);
	void	Close();

	uint32_t GetTotalSamples() const { return m_totalSamples; }
	uint32_t GetCommandCount() const { return m_commandCount; }

private:
	void	WriteHeader();
	void	FlushPendingSamples();
	void	WriteCommand(uint8_t cmd);
	void	WriteCommand(uint8_t cmd, uint8_t data1);
	void	WriteCommand(uint8_t cmd, uint8_t data1, uint8_t data2);
	void	WriteCommand16(uint8_t cmd, uint16_t data);
	void	WriteGD3Tag();
	void	WriteUTF16String(const char* str);

	FILE*		m_file;
	uint32_t	m_sampleRate;
	uint32_t	m_totalSamples;
	uint32_t	m_pendingSamples;
	uint32_t	m_commandCount;
	uint8_t		m_lastRegs[14];		// Track last register values to skip redundant writes
	long		m_dataStartPos;		// File position where VGM data starts
	uint32_t	m_loopOffset;		// Loop point offset (0 = no loop)
	uint32_t	m_loopSamples;		// Samples at loop point

	// YM2612 DAC support
	bool		m_ym2612Enabled;		// Track if YM2612 is used
	uint8_t		m_lastYM2612DacValue;	// Track last DAC value to skip redundant writes
	bool		m_ym2612DacEnabled;		// Track DAC enable state

	// GD3 tag data
	char*		m_gd3TrackNameEn;
	char*		m_gd3TrackNameJp;
	char*		m_gd3GameNameEn;
	char*		m_gd3GameNameJp;
	char*		m_gd3SystemNameEn;
	char*		m_gd3SystemNameJp;
	char*		m_gd3AuthorEn;
	char*		m_gd3AuthorJp;
	char*		m_gd3ReleaseDate;
	char*		m_gd3Creator;
	char*		m_gd3Notes;

	// VGM Header structure (v1.61)
	struct VGMHeader
	{
		uint32_t	ident;				// 0x00: "Vgm " (0x56 0x67 0x6D 0x20)
		uint32_t	eofOffset;			// 0x04: Offset to end of file (relative to this field)
		uint32_t	version;			// 0x08: Version number (0x161 for v1.61)
		uint32_t	sn76489Clock;		// 0x0C: SN76489 clock (0 = not used)
		uint32_t	ym2413Clock;		// 0x10: YM2413 clock (0 = not used)
		uint32_t	gd3Offset;			// 0x14: GD3 tag offset (0 = no tag)
		uint32_t	totalSamples;		// 0x18: Total samples
		uint32_t	loopOffset;			// 0x1C: Loop point offset (0 = no loop)
		uint32_t	loopSamples;		// 0x20: Loop samples
		uint32_t	rate;				// 0x24: Rate (50 for PAL, 60 for NTSC)
		uint16_t	snFeedback;			// 0x28: SN76489 feedback
		uint8_t		snShiftWidth;		// 0x2A: SN76489 shift register width
		uint8_t		snFlags;			// 0x2B: SN76489 flags
		uint32_t	ym2612Clock;		// 0x2C: YM2612 clock
		uint32_t	ym2151Clock;		// 0x30: YM2151 clock
		uint32_t	dataOffset;			// 0x34: VGM data offset (relative to 0x34)
		uint32_t	segaPcmClock;		// 0x38: Sega PCM clock
		uint32_t	spcmInterface;		// 0x3C: SPCM interface
		uint32_t	rf5c68Clock;		// 0x40: RF5C68 clock
		uint32_t	ym2203Clock;		// 0x44: YM2203 clock
		uint32_t	ym2608Clock;		// 0x48: YM2608 clock
		uint32_t	ym2610Clock;		// 0x4C: YM2610/YM2610B clock
		uint32_t	ym3812Clock;		// 0x50: YM3812 clock
		uint32_t	ym3526Clock;		// 0x54: YM3526 clock
		uint32_t	y8950Clock;			// 0x58: Y8950 clock
		uint32_t	ymf262Clock;		// 0x5C: YMF262 clock
		uint32_t	ymf278bClock;		// 0x60: YMF278B clock
		uint32_t	ymf271Clock;		// 0x64: YMF271 clock
		uint32_t	ymz280bClock;		// 0x68: YMZ280B clock
		uint32_t	rf5c164Clock;		// 0x6C: RF5C164 clock
		uint32_t	pwmClock;			// 0x70: PWM clock
		uint32_t	ay8910Clock;		// 0x74: AY8910 clock (YM2149 = 2000000)
		uint8_t		ay8910ChipType;		// 0x78: AY8910 chip type (0x10 = YM2149)
		uint8_t		ay8910Flags;		// 0x79: AY8910 flags
		uint8_t		ym2203Flags;		// 0x7A: YM2203/YM2608/YM2610 flags
		uint8_t		ym2608Flags;		// 0x7B: YM2608 flags
		uint8_t		volumeModifier;		// 0x7C: Volume modifier
		uint8_t		reserved1;			// 0x7D: Reserved
		uint8_t		loopBase;			// 0x7E: Loop base
		uint8_t		loopModifier;		// 0x7F: Loop modifier
		uint32_t	gbDmgClock;			// 0x80: Game Boy DMG clock
		uint32_t	nesApuClock;		// 0x84: NES APU clock
		uint32_t	multiPcmClock;		// 0x88: MultiPCM clock
		uint32_t	upd7759Clock;		// 0x8C: uPD7759 clock
		uint32_t	okim6258Clock;		// 0x90: OKIM6258 clock
		uint8_t		okim6258Flags;		// 0x94: OKIM6258 flags
		uint8_t		k054539Flags;		// 0x95: K054539 flags
		uint8_t		c140ChipType;		// 0x96: C140 chip type
		uint8_t		reserved2;			// 0x97: Reserved
		uint32_t	okim6295Clock;		// 0x98: OKIM6295 clock
		uint32_t	k051649Clock;		// 0x9C: K051649 clock
		uint32_t	k054539Clock;		// 0xA0: K054539 clock
		uint32_t	huc6280Clock;		// 0xA4: HuC6280 clock
		uint32_t	c140Clock;			// 0xA8: C140 clock
		uint32_t	k053260Clock;		// 0xAC: K053260 clock
		uint32_t	pokeyClock;			// 0xB0: Pokey clock
		uint32_t	qsoundClock;		// 0xB4: QSound clock
		uint32_t	scspClock;			// 0xB8: SCSP clock
		uint32_t	extraHeaderOffset;	// 0xBC: Extra header offset
		uint32_t	wonderSwanClock;	// 0xC0: WonderSwan clock
		uint32_t	vsuClock;			// 0xC4: VSU clock
		uint32_t	saa1099Clock;		// 0xC8: SAA1099 clock
		uint32_t	es5503Clock;		// 0xCC: ES5503 clock
		uint32_t	es5505Clock;		// 0xD0: ES5505/ES5506 clock
		uint8_t		es5503Channels;		// 0xD4: ES5503 channels
		uint8_t		es5505Channels;		// 0xD5: ES5505 channels
		uint8_t		c352ClockDivider;	// 0xD6: C352 clock divider
		uint8_t		reserved3;			// 0xD7: Reserved
		uint32_t	x1010Clock;			// 0xD8: X1-010 clock
		uint32_t	c352Clock;			// 0xDC: C352 clock
		uint32_t	ga20Clock;			// 0xE0: GA20 clock
		uint8_t		reserved4[28];		// 0xE4-0xFF: Reserved
	};
};
