#ifndef AUDIO_CORE_H
#define AUDIO_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

int audio_mix(int a, int b);
void audio_mix_buffer(int* out, int* in, int size);
int audio_square_wave(int phase, int amplitude);
int audio_saw_wave(int phase, int amplitude);
int audio_apply_volume(int sample, int volume);
void audio_apply_volume_buffer(int* buffer, int size, int volume);

#ifdef __cplusplus
}
#endif

#endif