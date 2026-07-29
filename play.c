#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
	char riff[4];
	uint32_t chunk_size;
	char wave[4];

	char fmt[4];
	uint32_t fmt_size;
	uint16_t audio_format;
	uint16_t channels;
	uint32_t sample_rate;
	uint32_t byte_rate;
	uint16_t block_align;
	uint16_t bits_per_sample;

	char data[4];
	uint32_t data_size;
} WAV_HEADER;

int main(int argc, char *argv[]) {

	if (argc < 4) {
		printf("Error: too few arguments\n");
		return -1;
	}

	FILE *raw = fopen(argv[1], "rb");
	FILE *wav = fopen(argv[2], "wb");

	if (!raw || !wav) {
		printf("Error: could not open file\n");
		return -1;
	}

	fseek(raw, 0, SEEK_END);
	uint32_t data_size = ftell(raw);
	rewind(raw);

	WAV_HEADER header = {0};

	memcpy(header.riff, "RIFF", 4);
	memcpy(header.wave, "WAVE", 4);
	memcpy(header.fmt, "fmt ", 4);
	memcpy(header.data, "data", 4);

	header.chunk_size = data_size + 36;

	header.fmt_size = 16;
	header.audio_format = 1;

	header.channels = 1;
	header.sample_rate = 44100;

	header.bits_per_sample = 16;

	header.byte_rate = header.sample_rate * header.channels * header.bits_per_sample / 8;
	printf("byte rate %d\n", header.byte_rate);
	header.block_align = header.channels * header.bits_per_sample / 8;
	printf("header block align %d\n",header.block_align);
	header.data_size = data_size;

	fwrite(&header, sizeof(WAV_HEADER),1,wav);
	
	int16_t buffer;
	size_t bytes;

	while ((bytes = fread(&buffer,1,sizeof(buffer),raw)) > 0) {
		float scaled = buffer * atoi(argv[3]);
		
		if (scaled > 32767.0f) {
			buffer = 32767;
		} else if (scaled < -32767.0f) {
			buffer = -32767;
		} else {
			buffer = (int16_t)scaled;
		}

		fwrite(&buffer,1,bytes,wav);
	}

	fclose(raw);
	fclose(wav);

	printf("Created %s\n", argv[2]);
	
	char command[256];

	snprintf(command,sizeof(command),"aplay %s",argv[2]);
	printf("%s\n",command);
	printf("%lu\n",sizeof(WAV_HEADER));
	printf("Now Playing %s\n", argv[2]);
	system(command);
	return 1;

}
