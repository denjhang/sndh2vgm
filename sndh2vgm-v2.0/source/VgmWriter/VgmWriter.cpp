/*--------------------------------------------------------------------
	VGM Writer
	Writes VGM (Video Game Music) format files
	For SNDH to VGM conversion
--------------------------------------------------------------------*/
#include "VgmWriter.h"
#include <string.h>
#include <stdlib.h>

// VGM Commands
#define VGM_CMD_YM2149_WRITE	0xA0	// 0xA0 rr dd - Write value dd to register rr
#define VGM_CMD_YM2612_PORT0	0x52	// 0x52 rr dd - Write to YM2612 port 0
#define VGM_CMD_YM2612_PORT1	0x53	// 0x53 rr dd - Write to YM2612 port 1
#define VGM_CMD_WAIT_SAMPLES	0x61	// 0x61 nn nn - Wait n samples (16-bit LE)
#define VGM_CMD_WAIT_60HZ		0x62	// Wait 735 samples (1/60 second at 44.1kHz)
#define VGM_CMD_WAIT_50HZ		0x63	// Wait 882 samples (1/50 second at 44.1kHz)
#define VGM_CMD_END				0x66	// End of sound data

static char* strdup_safe(const char* str)
{
	if (!str) return nullptr;
	size_t len = strlen(str) + 1;
	char* dup = (char*)malloc(len);
	if (dup) memcpy(dup, str, len);
	return dup;
}

VgmWriter::VgmWriter()
	: m_file(nullptr)
	, m_sampleRate(44100)
	, m_totalSamples(0)
	, m_pendingSamples(0)
	, m_commandCount(0)
	, m_dataStartPos(0)
	, m_loopOffset(0)
	, m_loopSamples(0)
	, m_ym2612Enabled(false)
	, m_lastYM2612DacValue(0x80)
	, m_ym2612DacEnabled(false)
	, m_gd3TrackNameEn(nullptr)
	, m_gd3TrackNameJp(nullptr)
	, m_gd3GameNameEn(nullptr)
	, m_gd3GameNameJp(nullptr)
	, m_gd3SystemNameEn(nullptr)
	, m_gd3SystemNameJp(nullptr)
	, m_gd3AuthorEn(nullptr)
	, m_gd3AuthorJp(nullptr)
	, m_gd3ReleaseDate(nullptr)
	, m_gd3Creator(nullptr)
	, m_gd3Notes(nullptr)
{
	memset(m_lastRegs, 0, sizeof(m_lastRegs));
}

VgmWriter::~VgmWriter()
{
	Close();
	free(m_gd3TrackNameEn);
	free(m_gd3TrackNameJp);
	free(m_gd3GameNameEn);
	free(m_gd3GameNameJp);
	free(m_gd3SystemNameEn);
	free(m_gd3SystemNameJp);
	free(m_gd3AuthorEn);
	free(m_gd3AuthorJp);
	free(m_gd3ReleaseDate);
	free(m_gd3Creator);
	free(m_gd3Notes);
}

bool VgmWriter::Open(const char* filename, uint32_t sampleRate)
{
	if (m_file)
		Close();

	m_file = fopen(filename, "wb");
	if (!m_file)
		return false;

	m_sampleRate = sampleRate;
	m_totalSamples = 0;
	m_pendingSamples = 0;
	m_commandCount = 0;
	m_ym2612Enabled = false;
	m_lastYM2612DacValue = 0x80;
	m_ym2612DacEnabled = false;
	memset(m_lastRegs, 0, sizeof(m_lastRegs));

	// Write header (will be updated in Close())
	WriteHeader();

	// Remember where VGM data starts
	m_dataStartPos = ftell(m_file);

	return true;
}

void VgmWriter::WriteHeader()
{
	VGMHeader header;
	memset(&header, 0, sizeof(header));

	// VGM identifier
	header.ident = 0x206D6756;  // "Vgm " in little-endian

	// Version 1.61
	header.version = 0x00000161;

	// YM2149 (AY8910) configuration
	header.ay8910Clock = 2000000;		// 2 MHz
	header.ay8910ChipType = 0x10;		// YM2149
	header.ay8910Flags = 0x00;

	// YM2612 configuration (if used)
	if (m_ym2612Enabled)
	{
		header.ym2612Clock = 7670454;	// Genesis/Mega Drive clock
	}

	// Data offset (relative to 0x34)
	// We use 0x100 as absolute position, so offset = 0x100 - 0x34 = 0xCC
	header.dataOffset = 0x000000CC;

	// Rate (50 Hz for PAL Atari ST)
	header.rate = 50;

	// Write header
	fwrite(&header, sizeof(header), 1, m_file);

	// Pad to 0x100 bytes (256 bytes total header size)
	uint8_t padding[256 - sizeof(VGMHeader)];
	memset(padding, 0, sizeof(padding));
	fwrite(padding, sizeof(padding), 1, m_file);
}

void VgmWriter::WriteYM2149Register(uint8_t reg, uint8_t value)
{
	if (reg >= 14)
		return;

	// Skip redundant writes (same value to same register)
	// EXCEPT for register 13 (envelope shape) - writing the same value restarts the envelope!
	// This is critical for "Sync Buzzer" effects in SNDH music
	if (reg != 13 && m_lastRegs[reg] == value)
		return;

	m_lastRegs[reg] = value;

	// Flush any pending wait samples before register write
	FlushPendingSamples();

	// Write YM2149 register command: 0xA0 rr dd
	WriteCommand(VGM_CMD_YM2149_WRITE, reg, value);
}

void VgmWriter::WriteYM2612Register(uint8_t port, uint8_t reg, uint8_t value)
{
	m_ym2612Enabled = true;

	// Flush any pending wait samples before register write
	FlushPendingSamples();

	// Write YM2612 register command: 0x52 (port 0) or 0x53 (port 1)
	uint8_t cmd = (port == 0) ? VGM_CMD_YM2612_PORT0 : VGM_CMD_YM2612_PORT1;
	WriteCommand(cmd, reg, value);
}

void VgmWriter::WriteYM2612DacSample(uint8_t sample)
{
	// Skip redundant writes (same sample value)
	if (sample == m_lastYM2612DacValue)
		return;

	m_lastYM2612DacValue = sample;
	WriteYM2612Register(0, 0x2A, sample);
}

void VgmWriter::EnableYM2612Dac(bool enable)
{
	if (m_ym2612DacEnabled == enable)
		return;

	m_ym2612DacEnabled = enable;
	uint8_t value = enable ? 0x80 : 0x00;
	WriteYM2612Register(0, 0x2B, value);
}

void VgmWriter::WriteSamples(uint32_t sampleCount)
{
	m_pendingSamples += sampleCount;
	m_totalSamples += sampleCount;
}

void VgmWriter::FlushPendingSamples()
{
	if (m_pendingSamples == 0)
		return;

	uint32_t remaining = m_pendingSamples;

	// Optimize common wait periods
	// 735 samples = 1/60 second at 44.1kHz
	// 882 samples = 1/50 second at 44.1kHz
	while (remaining >= 882)
	{
		WriteCommand(VGM_CMD_WAIT_50HZ);
		remaining -= 882;
	}

	while (remaining >= 735)
	{
		WriteCommand(VGM_CMD_WAIT_60HZ);
		remaining -= 735;
	}

	// Write remaining samples with 0x61 command
	if (remaining > 0)
	{
		WriteCommand16(VGM_CMD_WAIT_SAMPLES, (uint16_t)remaining);
	}

	m_pendingSamples = 0;
}

void VgmWriter::Close()
{
	if (!m_file)
		return;

	// Flush any pending samples
	FlushPendingSamples();

	// Write end of data command
	WriteCommand(VGM_CMD_END);

	// Remember end of VGM data position
	long vgmDataEndPos = ftell(m_file);

	// Write GD3 tag if we have any tag data
	long gd3Offset = 0;
	if (m_gd3TrackNameEn || m_gd3GameNameEn || m_gd3SystemNameEn ||
	    m_gd3AuthorEn || m_gd3ReleaseDate || m_gd3Creator || m_gd3Notes)
	{
		long gd3StartPos = ftell(m_file);
		WriteGD3Tag();
		gd3Offset = gd3StartPos - 0x14;  // Relative to 0x14
	}

	// Get current file position (end of file)
	long endPos = ftell(m_file);

	// Update header with final values
	fseek(m_file, 0, SEEK_SET);

	VGMHeader header;
	memset(&header, 0, sizeof(header));

	// VGM identifier
	header.ident = 0x206D6756;  // "Vgm " in little-endian

	// EOF offset (relative to 0x04)
	header.eofOffset = endPos - 0x04;

	// Version 1.61
	header.version = 0x00000161;

	// GD3 offset
	header.gd3Offset = gd3Offset;

	// Total samples
	header.totalSamples = m_totalSamples;

	// Loop offset and samples
	if (m_loopOffset > 0)
	{
		// Loop offset is relative to 0x1C
		header.loopOffset = m_loopOffset;

		// Loop samples = total samples - samples at loop point
		// This is the number of samples from loop point to end
		header.loopSamples = m_totalSamples - m_loopSamples;

		// Validate: loop samples must be > 0
		if (header.loopSamples == 0)
		{
			// Invalid loop, clear it
			header.loopOffset = 0;
			header.loopSamples = 0;
		}
	}

	// YM2149 (AY8910) configuration
	header.ay8910Clock = 2000000;		// 2 MHz
	header.ay8910ChipType = 0x10;		// YM2149
	header.ay8910Flags = 0x00;

	// YM2612 configuration (if used)
	if (m_ym2612Enabled)
	{
		header.ym2612Clock = 7670454;	// Genesis/Mega Drive clock
	}

	// Data offset (relative to 0x34)
	header.dataOffset = 0x000000CC;

	// Rate (50 Hz for PAL Atari ST)
	header.rate = 50;

	// Write updated header
	fwrite(&header, sizeof(header), 1, m_file);

	// Close file
	fclose(m_file);
	m_file = nullptr;
}

void VgmWriter::WriteCommand(uint8_t cmd)
{
	fwrite(&cmd, 1, 1, m_file);
	m_commandCount++;
}

void VgmWriter::WriteCommand(uint8_t cmd, uint8_t data1)
{
	fwrite(&cmd, 1, 1, m_file);
	fwrite(&data1, 1, 1, m_file);
	m_commandCount++;
}

void VgmWriter::WriteCommand(uint8_t cmd, uint8_t data1, uint8_t data2)
{
	fwrite(&cmd, 1, 1, m_file);
	fwrite(&data1, 1, 1, m_file);
	fwrite(&data2, 1, 1, m_file);
	m_commandCount++;
}

void VgmWriter::WriteCommand16(uint8_t cmd, uint16_t data)
{
	fwrite(&cmd, 1, 1, m_file);
	uint8_t lo = data & 0xFF;
	uint8_t hi = (data >> 8) & 0xFF;
	fwrite(&lo, 1, 1, m_file);
	fwrite(&hi, 1, 1, m_file);
	m_commandCount++;
}

void VgmWriter::SetGD3Tags(const char* trackNameEn, const char* trackNameJp,
                            const char* gameNameEn, const char* gameNameJp,
                            const char* systemNameEn, const char* systemNameJp,
                            const char* authorEn, const char* authorJp,
                            const char* releaseDate, const char* creator, const char* notes)
{
	free(m_gd3TrackNameEn); m_gd3TrackNameEn = strdup_safe(trackNameEn);
	free(m_gd3TrackNameJp); m_gd3TrackNameJp = strdup_safe(trackNameJp);
	free(m_gd3GameNameEn); m_gd3GameNameEn = strdup_safe(gameNameEn);
	free(m_gd3GameNameJp); m_gd3GameNameJp = strdup_safe(gameNameJp);
	free(m_gd3SystemNameEn); m_gd3SystemNameEn = strdup_safe(systemNameEn);
	free(m_gd3SystemNameJp); m_gd3SystemNameJp = strdup_safe(systemNameJp);
	free(m_gd3AuthorEn); m_gd3AuthorEn = strdup_safe(authorEn);
	free(m_gd3AuthorJp); m_gd3AuthorJp = strdup_safe(authorJp);
	free(m_gd3ReleaseDate); m_gd3ReleaseDate = strdup_safe(releaseDate);
	free(m_gd3Creator); m_gd3Creator = strdup_safe(creator);
	free(m_gd3Notes); m_gd3Notes = strdup_safe(notes);
}

void VgmWriter::SetLoopPoint()
{
	if (!m_file)
		return;

	// Record current position as loop point
	long currentPos = ftell(m_file);
	m_loopOffset = currentPos - m_dataStartPos;
	m_loopSamples = m_totalSamples;
}

void VgmWriter::WriteUTF16String(const char* str)
{
	if (!str) str = "";

	// Convert ASCII/UTF-8 to UTF-16LE
	while (*str)
	{
		uint16_t ch = (uint8_t)*str++;
		fwrite(&ch, 2, 1, m_file);
	}

	// Write null terminator
	uint16_t null = 0;
	fwrite(&null, 2, 1, m_file);
}

void VgmWriter::WriteGD3Tag()
{
	if (!m_file)
		return;

	// Remember position for GD3 offset calculation
	long gd3StartPos = ftell(m_file);

	// GD3 header
	uint32_t gd3Ident = 0x20336447;  // "Gd3 " in little-endian
	uint32_t gd3Version = 0x00000100;  // Version 1.00

	fwrite(&gd3Ident, 4, 1, m_file);
	fwrite(&gd3Version, 4, 1, m_file);

	// Remember position for length field
	long lengthPos = ftell(m_file);
	uint32_t gd3Length = 0;
	fwrite(&gd3Length, 4, 1, m_file);  // Placeholder

	// Write all GD3 strings
	WriteUTF16String(m_gd3TrackNameEn);
	WriteUTF16String(m_gd3TrackNameJp);
	WriteUTF16String(m_gd3GameNameEn);
	WriteUTF16String(m_gd3GameNameJp);
	WriteUTF16String(m_gd3SystemNameEn);
	WriteUTF16String(m_gd3SystemNameJp);
	WriteUTF16String(m_gd3AuthorEn);
	WriteUTF16String(m_gd3AuthorJp);
	WriteUTF16String(m_gd3ReleaseDate);
	WriteUTF16String(m_gd3Creator);
	WriteUTF16String(m_gd3Notes);

	// Calculate and write length
	long endPos = ftell(m_file);
	gd3Length = endPos - lengthPos - 4;
	fseek(m_file, lengthPos, SEEK_SET);
	fwrite(&gd3Length, 4, 1, m_file);
	fseek(m_file, endPos, SEEK_SET);
}
