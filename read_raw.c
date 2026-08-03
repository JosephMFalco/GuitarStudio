#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <SDL2/SDL.h>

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

int main(void) {
	
	const int HEIGHT = 600;
	const int WIDTH = 800;
		
	FILE *raw = fopen("test.wav","rb");
	WAV_HEADER header = {0};
	char buf[1024];

	fread(&header,sizeof(WAV_HEADER),1,raw);
	printf("Sample Rate: %d\n",header.sample_rate);
	printf("Byte Rate: %d\n", header.byte_rate);
	printf("Bits per Sample: %d\n", header.bits_per_sample);
	printf("Channels: %d\n", header.channels);
	int num_samples = header.data_size / sizeof(int16_t);
	int16_t *samples = malloc(num_samples * sizeof(int16_t));

	fread(samples, sizeof(int16_t), num_samples, raw);
	
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		printf("SDL ERROR %s\n", SDL_GetError());
		return 1;
	}

	SDL_Window *window = SDL_CreateWindow("Wave",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,SDL_WINDOW_SHOWN);
	
	if (window == NULL) {
		printf("SDL ERROR: %s\n", SDL_GetError());
		return 1;
	}

	SDL_Renderer *ren = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

	if (ren == NULL) {
		printf("Renderer Error: %s\n",SDL_GetError());
		return 1;
	}

	SDL_SetRenderDrawColor(ren,0,0,0,255);
	SDL_RenderClear(ren);
	SDL_SetRenderDrawColor(ren,0,255,0,255);
	
	float y, y_max, y_min = 0;
	float x = 0;
	float time = 0;

	SDL_Point *points = malloc(num_samples * sizeof(SDL_Point)); 

	for (int i = 0; i < num_samples; i++) {
		time = (float)i/header.sample_rate;
		y = HEIGHT/2 - (samples[i] * 0.01f);
		x = (float)i*800/num_samples;
	
		points[i].x = x;
		points[i].y = y;
	}
	SDL_RenderDrawLines(ren,points,num_samples);	
	SDL_RenderPresent(ren);
	SDL_Delay(10000);
	free(points);
	SDL_DestroyWindow(window);
	SDL_Quit();

	fclose(raw);
	printf("\n");	
	return 1;

}

