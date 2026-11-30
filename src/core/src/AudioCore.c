#include "../inc/AudioCore.h"
#include "../inc/asm_audio.h"

int audio_mix(int a, int b) { 
    return mix_audio_fast(a, b); 
}

void audio_mix_buffer(int* out, int* in, int size) { 
    mix_buffer_fast(out, in, size); 
}

int audio_square_wave(int phase, int amplitude) { 
    return square_wave_fast(phase, amplitude); 
}

int audio_saw_wave(int phase, int amplitude) { 
    return saw_wave_fast(phase, amplitude); 
}

int audio_apply_volume(int sample, int volume) { 
    return apply_volume_fast(sample, volume); 
}

void audio_apply_volume_buffer(int* buffer, int size, int volume) { 
    apply_volume_buffer_fast(buffer, size, volume); 
}