#ifndef AUDIO_H
#define AUDIO_H

#include "cpu.h"
#include <SDL2/SDL.h>
#include <stdbool.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0
#define POS_AMPLITUDE 0.3
#define NEG_AMPLITUDE -0.3

typedef struct Audio *t_audio;

void audio_callback(void *userdata, Uint8 *stream, int len);
t_audio init_audio(void);
void audio_update(t_audio audio, t_chip8 chip8);
void close_audio(t_audio audio);

#endif // !AUDIO_H
