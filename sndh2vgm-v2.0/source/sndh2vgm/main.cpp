/*--------------------------------------------------------------------
	SNDH to VGM Converter
	Console application to convert Atari ST SNDH files to VGM format
--------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include "../AtariAudio/SndhFile.h"
#include "../VgmWriter/VgmWriter.h"

// Global VGM writer for callback
static VgmWriter* g_vgmWriter = nullptr;

// Callback function for YM2149 register writes
static void OnYM2149RegisterWrite(void* userData, uint8_t reg, uint8_t value)
{
	VgmWriter* vgm = (VgmWriter*)userData;
	if (vgm)
	{
		vgm->WriteYM2149Register(reg, value);
	}
}

// Load file into memory
static uint8_t* LoadFile(const char* filename, int* outSize)
{
	FILE* f = fopen(filename, "rb");
	if (!f)
	{
		printf("Error: Cannot open file '%s'\n", filename);
		return nullptr;
	}

	fseek(f, 0, SEEK_END);
	int size = ftell(f);
	fseek(f, 0, SEEK_SET);

	uint8_t* buffer = (uint8_t*)malloc(size);
	if (!buffer)
	{
		printf("Error: Cannot allocate memory for file\n");
		fclose(f);
		return nullptr;
	}

	fread(buffer, 1, size, f);
	fclose(f);

	*outSize = size;
	return buffer;
}

int main(int argc, char* argv[])
{
	printf("SNDH to VGM Converter v1.0\n");
	printf("==========================\n\n");

	// Parse arguments
	if (argc < 3)
	{
		printf("Usage: sndh2vgm <input.snd> <output.vgm> [subsong] [loops] [--ym2612]\n\n");
		printf("Arguments:\n");
		printf("  input.snd   - Input SNDH/SND file\n");
		printf("  output.vgm  - Output VGM file\n");
		printf("  subsong     - Subsong number (default: 1)\n");
		printf("  loops       - Number of loops to render (default: 2, max: 10)\n");
		printf("  --ym2612    - Convert STE DAC to YM2612 DAC (experimental)\n\n");
		printf("Behavior:\n");
		printf("  - Renders specified number of loops + loop point\n");
		printf("  - Loop point always set at SNDH's TIME tag duration\n");
		printf("  - VGM players can loop infinitely from the loop point\n");
		printf("  - Default 2 loops ensures reliable playback\n\n");
		printf("Examples:\n");
		printf("  sndh2vgm alive_8-quest.snd output.vgm\n");
		printf("    (2 loops + loop point, default)\n");
		printf("  sndh2vgm alive_8-quest.snd output.vgm 1 3\n");
		printf("    (3 loops + loop point)\n");
		printf("  sndh2vgm 2072.sndh output.vgm 1 2 --ym2612\n");
		printf("    (Convert STE DAC to YM2612 DAC)\n\n");
		return 1;
	}

	const char* inputFile = argv[1];
	const char* outputFile = argv[2];
	int subsong = (argc > 3) ? atoi(argv[3]) : 1;
	int loopCount = (argc > 4) ? atoi(argv[4]) : 2;  // Default 2 loops for reliability

	// Check for --ym2612 flag
	bool enableYM2612 = false;
	for (int i = 3; i < argc; i++)
	{
		if (strcmp(argv[i], "--ym2612") == 0)
		{
			enableYM2612 = true;
			break;
		}
	}

	// Validate parameters
	if (subsong < 1)
		subsong = 1;
	if (loopCount < 1)
		loopCount = 1;
	if (loopCount > 10)
		loopCount = 10;  // Limit to 10 loops to avoid huge files

	printf("Input file:  %s\n", inputFile);
	printf("Output file: %s\n", outputFile);
	printf("Subsong:     %d\n", subsong);
	printf("Loop count:  %d\n", loopCount);
	printf("YM2612 DAC:  %s\n\n", enableYM2612 ? "Enabled" : "Disabled");

	// Load SNDH file
	printf("Loading SNDH file...\n");
	int fileSize = 0;
	uint8_t* fileData = LoadFile(inputFile, &fileSize);
	if (!fileData)
	{
		return 1;
	}

	// Initialize SNDH player
	SndhFile sndh;
	const uint32_t sampleRate = 44100;
	if (!sndh.Load(fileData, fileSize, sampleRate))
	{
		printf("Error: Failed to load SNDH file\n");
		free(fileData);
		return 1;
	}

	// Get subsong info
	int subsongCount = sndh.GetSubsongCount();
	printf("Available subsongs: %d\n", subsongCount);

	if (subsong < 1 || subsong > subsongCount)
	{
		printf("Error: Invalid subsong number (available: 1-%d)\n", subsongCount);
		free(fileData);
		return 1;
	}

	SndhFile::SubSongInfo info;
	if (!sndh.GetSubsongInfo(subsong, info))  // GetSubsongInfo expects 1-based index
	{
		printf("Error: Failed to get subsong info\n");
		free(fileData);
		return 1;
	}

	printf("Title:       %s\n", info.musicName ? info.musicName : "Unknown");
	printf("Author:      %s\n", info.musicAuthor ? info.musicAuthor : "Unknown");
	printf("Year:        %s\n", info.year ? info.year : "Unknown");
	printf("Subsongs:    %d\n", info.subsongCount);

	// Calculate song duration from SNDH info
	int sndhDurationSec = 0;
	if (info.playerTickCount > 0 && info.playerTickRate > 0)
	{
		sndhDurationSec = info.playerTickCount / info.playerTickRate;
		printf("SNDH length: %d seconds (%d:%02d)\n", sndhDurationSec, sndhDurationSec / 60, sndhDurationSec % 60);
	}

	// Determine single-loop duration from SNDH TIME tag
	// This is the natural loop point for the music
	int singleLoopDuration = 0;
	if (sndhDurationSec > 0)
	{
		// Use SNDH duration as single loop duration
		singleLoopDuration = sndhDurationSec;
	}
	else
	{
		// No SNDH duration, use default 2 minutes per loop
		singleLoopDuration = 120;
	}

	// Render specified number of loops
	// Default 2 loops ensures reliable VGM loop point
	int durationSec = singleLoopDuration * loopCount;

	printf("Loop duration: %d seconds (%d:%02d)\n", singleLoopDuration, singleLoopDuration / 60, singleLoopDuration % 60);
	printf("Rendering %d loop%s\n", loopCount, loopCount > 1 ? "s" : "");
	printf("Total duration: %d seconds (%d:%02d)\n", durationSec, durationSec / 60, durationSec % 60);

	printf("\n");

	// Initialize VGM writer
	printf("Creating VGM file...\n");
	VgmWriter vgm;
	if (!vgm.Open(outputFile, sampleRate))
	{
		printf("Error: Cannot create output file '%s'\n", outputFile);
		free(fileData);
		return 1;
	}

	// Set GD3 tags
	char systemName[64];
	snprintf(systemName, sizeof(systemName), "Atari ST%s", info.year && atoi(info.year) >= 1989 ? "e" : "");

	// Get file modification date
	struct stat fileStat;
	char dateStr[32] = "";
	if (stat(inputFile, &fileStat) == 0)
	{
		struct tm* timeinfo = localtime(&fileStat.st_mtime);
		strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", timeinfo);
	}

	vgm.SetGD3Tags(
		info.musicName ? info.musicName : "Unknown",  // Track name (English)
		"",                                             // Track name (Japanese)
		"SNDH",                                         // Game name (English)
		"",                                             // Game name (Japanese)
		systemName,                                     // System name (English)
		"",                                             // System name (Japanese)
		info.musicAuthor ? info.musicAuthor : "Unknown", // Author (English)
		"",                                             // Author (Japanese)
		dateStr,                                        // Release date
		"Denjhang",                                     // VGM creator (Ripper)
		"sndh2vgm by Claude & Denjhang"                 // Notes
	);

	// Initialize subsong
	printf("Initializing subsong %d...\n", subsong);
	if (!sndh.InitSubSong(subsong))  // InitSubSong also expects 1-based index
	{
		printf("Error: Failed to initialize subsong\n");
		vgm.Close();
		free(fileData);
		return 1;
	}

	// Set up callback AFTER InitSubSong (which calls Reset and clears callbacks)
	sndh.m_atariMachine.SetYM2149RegisterCallback(OnYM2149RegisterWrite, &vgm);

	// Render audio and log to VGM
	printf("Converting...\n");
	const int totalSamples = sampleRate * durationSec;
	const int loopPointSamples = sampleRate * singleLoopDuration;
	int16_t sample;
	uint32_t debugInfo;

	// SNDH files implicitly loop at the TIME tag duration
	// We always set a loop point at the SNDH's natural loop length
	bool loopPointSet = false;

	// Track STE DAC usage and conversion
	bool steDacDetected = false;
	int steDacActiveCount = 0;
	int sampleCheckInterval = sampleRate;  // Check every second

	int lastPercent = -1;
	for (int pos = 0; pos < totalSamples; pos++)
	{
		// Render one sample at a time for accurate timing
		// Use debugInfo to detect STE DAC activity
		sndh.AudioRender(&sample, 1, &debugInfo);

		// Check for STE DAC activity (bit 24-31 contains STE DAC level)
		uint8_t steDacLevel = (debugInfo >> 24) & 0xFF;
		if (steDacLevel != 0)
		{
			steDacActiveCount++;

			if (enableYM2612)
			{
				// Enable YM2612 DAC on first STE DAC sample
				if (!steDacDetected)
				{
					vgm.EnableYM2612Dac(true);
					steDacDetected = true;
				}

				// Convert signed 8-bit to unsigned 8-bit centered at 0x80
				// STE DAC: -128 to +127 (signed)
				// YM2612: 0x00 to 0xFF (unsigned, centered at 0x80)
				uint8_t ym2612Sample = (uint8_t)((int8_t)steDacLevel + 0x80);
				vgm.WriteYM2612DacSample(ym2612Sample);
			}
		}
		else if (steDacDetected && enableYM2612)
		{
			// Write silence when STE DAC is inactive
			vgm.WriteYM2612DacSample(0x80);
		}

		// Notify VGM writer that one sample was rendered
		vgm.WriteSamples(1);

		// Set loop point at SNDH's natural loop length
		// Must be done AFTER rendering the loop content
		if (!loopPointSet && pos + 1 >= loopPointSamples)
		{
			vgm.SetLoopPoint();
			loopPointSet = true;
			printf("\rLoop point set at %d seconds (SNDH natural loop)\n", singleLoopDuration);
		}

		// Progress display (every 1% or every second)
		if (pos % (sampleRate) == 0)
		{
			int percent = (pos * 100) / totalSamples;
			if (percent != lastPercent)
			{
				lastPercent = percent;
				printf("\rProgress: %3d%% (%d/%d seconds)", percent, pos / sampleRate, durationSec);
				fflush(stdout);
			}
		}
	}

	printf("\rProgress: 100%% (%d/%d seconds)\n", durationSec, durationSec);

	// Report STE DAC usage
	if (steDacActiveCount > 0)
	{
		float steDacPercent = (steDacActiveCount * 100.0f) / totalSamples;

		if (enableYM2612)
		{
			printf("\n*** STE DAC converted to YM2612 DAC ***\n");
			printf("STE DAC samples converted: %d / %d (%.2f%%)\n",
			       steDacActiveCount, totalSamples, steDacPercent);
		}
		else
		{
			printf("\n*** WARNING: STE DAC detected! ***\n");
			printf("STE DAC active samples: %d / %d (%.2f%%)\n",
			       steDacActiveCount, totalSamples, steDacPercent);
			printf("VGM format does NOT support STE DAC (PCM samples).\n");
			printf("The converted VGM will be missing PWM/sample-based sounds.\n");
			printf("Use --ym2612 option to convert STE DAC to YM2612 DAC.\n");
		}
	}

	// Finalize VGM file
	printf("\nFinalizing VGM file...\n");
	vgm.Close();

	// Display statistics
	printf("\nConversion complete!\n");
	printf("Total samples:   %u\n", vgm.GetTotalSamples());
	printf("VGM commands:    %u\n", vgm.GetCommandCount());

	// Get output file size
	FILE* f = fopen(outputFile, "rb");
	if (f)
	{
		fseek(f, 0, SEEK_END);
		int size = ftell(f);
		fclose(f);
		printf("File size:       %.1f KB\n", size / 1024.0f);
	}

	printf("\nOutput: %s\n", outputFile);

	// Cleanup
	free(fileData);

	return 0;
}
