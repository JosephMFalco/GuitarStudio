#include <alsa/asoundlib.h>
#include <stdio.h>
#include <signal.h>

volatile int running = 1;

void handle_signal(int sig) {
	running = 0;
}

int main(int argc, char *argv[]) {
	
	if (argc < 2) {
		printf("Error, too few args");
		return -1;
	}

	signal(SIGINT, handle_signal);
	FILE *file = fopen(argv[1], "wb");
	snd_pcm_t *capture;
	snd_pcm_hw_params_t *params;
	
	
	int result = snd_pcm_open(&capture,"hw:1,0",SND_PCM_STREAM_CAPTURE,0);
	
	snd_pcm_hw_params_malloc(&params);
	snd_pcm_hw_params_any(capture, params);

	snd_pcm_hw_params_set_access(capture, params, SND_PCM_ACCESS_RW_INTERLEAVED);
	
	snd_pcm_hw_params_set_format(capture,params,SND_PCM_FORMAT_S16_LE);

	unsigned int rate = 44100;

	snd_pcm_hw_params_set_rate_near(capture,params,&rate,NULL);
	snd_pcm_hw_params_set_channels(capture,params,1);
	snd_pcm_hw_params(capture,params);
	snd_pcm_hw_params_free(params);

	printf("result %d\n",result);

	int16_t buffer[1024];

	while(running) {
		int frames = snd_pcm_readi(capture,buffer,512);
		printf("return value %d\n",frames);
		if (frames > 0) {
			fwrite(buffer,sizeof(int16_t),frames,file);
		} else {
			printf("error: %s\n", snd_strerror(frames));
			break;
		}
	}
	fclose(file);
	snd_pcm_close(capture);
	
}

