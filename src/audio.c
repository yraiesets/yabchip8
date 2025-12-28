#include "../includes/audio.h"
#include <SDL_audio.h>
#include <SDL_error.h>
#include <math.h>
#include <stdint.h>

struct Audio {
  double phase;
  bool playing;
  SDL_AudioDeviceID audio_device;
};

void audio_callback(void *userdata, Uint8 *stream, int len) {
  t_audio audio = (t_audio)userdata;
  int16_t *buffer = (int16_t *)stream;
  int samples = len / sizeof(int16_t);

  for (int i = 0; i < samples; i++) {
    if (audio->playing) {

      double square_wave =
          sin(audio->phase) > 0 ? POS_AMPLITUDE : NEG_AMPLITUDE;

      buffer[i] = (int16_t)(square_wave * INT16_MAX);

      audio->phase += 2.0 * M_PI * FREQUENCY / SAMPLE_RATE;
      if (audio->phase > 2.0 * M_PI)
        audio->phase -= 2.0 * M_PI;
    } else {

      buffer[i] = 0;
    }
  }
}

t_audio init_audio(void) {

  t_audio audio = calloc(1, sizeof(struct Audio));

  const SDL_AudioSpec spec = {.freq = SAMPLE_RATE,
                              .format = AUDIO_S16SYS,
                              .channels = 1,
                              .samples = 512,
                              .callback = audio_callback,
                              .userdata = audio};

  audio->audio_device = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);

  SDL_PauseAudioDevice(audio->audio_device, 0);

  return audio;
}

void audio_update(t_audio audio, t_chip8 chip8) {
  audio->playing = (chip8_get_sound_timer(chip8) > 0);
}

void close_audio(t_audio audio) {
  SDL_CloseAudioDevice(audio->audio_device);
  free(audio);
}
