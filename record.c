#include <alsa/asoundlib.h>
#include <stdio.h>
#include <signal.h>

volatile int running = 1;

void handle_signal(int sig) {
	running = 0;
}

int main(int argc, char *argv[]) {
	
	if (argc < 2) {
		printf("Error, too few args\n");
		return -1;
	}
	
	int err;
	signal(SIGINT, handle_signal);
	FILE *file = fopen(argv[1], "wb");
	snd_pcm_t *capture;
	snd_pcm_t *playback;
	snd_pcm_hw_params_t *params, *ct_params;
	
	if ((err = snd_pcm_open(&playback,"default",SND_PCM_STREAM_PLAYBACK,0)) < 0) {
		printf("Playback open error: %s\n", snd_strerror(err));
		exit(0);
	}

	if ((err = snd_pcm_set_params(playback,SND_PCM_FORMAT_S16_LE,SND_PCM_ACCESS_RW_INTERLEAVED,1,44100,1,500000)) < 0) {
		printf("Playback open error: %s\n", snd_strerror(err));
		exit(0);
	}
	
	err = snd_pcm_open(&capture,"hw:1,0",SND_PCM_STREAM_CAPTURE,0);
	if (err < 0) {
		printf("Error opening caputure stream: %s\n", snd_strerror(err));
	}
	
	snd_pcm_hw_params_malloc(&params);
	snd_pcm_hw_params_any(capture, params);

	snd_pcm_hw_params_set_access(capture, params, SND_PCM_ACCESS_RW_INTERLEAVED);
	
	snd_pcm_hw_params_set_format(capture,params,SND_PCM_FORMAT_S16_LE);

	unsigned int rate = 44100;

	snd_pcm_hw_params_set_rate_near(capture,params,&rate,NULL);
	printf("rate: %d\n",rate);
	snd_pcm_hw_params_set_channels(capture,params,1);
	snd_pcm_hw_params(capture,params);
	snd_pcm_hw_params_free(params);

	int16_t buffer[1024];
	printf("init\n");
	while(running) {
		int frames = snd_pcm_readi(capture,buffer,1024);
		if (frames < 0) {
			frames = snd_pcm_recover(capture,frames,0);
		}
		if (frames < 0) {
			printf("snd_pcm_readi failed: %s\n",snd_strerror(frames));
		}

		frames = snd_pcm_writei(playback,buffer,1024);
		printf("return value %d\n",frames);
		if (frames > 0) {
			fwrite(buffer,sizeof(int16_t),frames,file);
		} else {
			frames = snd_pcm_recover(playback,frames,0);
		}
		if (frames < 0) {
			printf("snd_pcm_writei failed: %s\n",snd_strerror(frames));
		}
		
	}
	fclose(file);
	snd_pcm_close(capture);
	
}

