/* Renders a sine wave through the engine. Needs no audio device. */
#include <stdio.h>
#include <string.h>

#include "miniaudio.h"

#define CHECK(condition)                                         \
    do {                                                         \
        if (!(condition)) {                                      \
            fprintf(stderr, "line %d: %s\n", __LINE__, #condition); \
            return 1;                                            \
        }                                                        \
    } while (0)

int main(void)
{
    static ma_engine engine;
    static ma_waveform waveform;
    static ma_sound sound;
    static float frames[2 * 480];
    ma_engine_config engine_config = ma_engine_config_init();
    ma_waveform_config waveform_config =
        ma_waveform_config_init(ma_format_f32, 2, 48000, ma_waveform_type_sine, 0.5, 440);
    ma_uint64 frames_read = 0;
    float peak = 0;
    int i;

    CHECK(strcmp(ma_version_string(), MA_VERSION_STRING) == 0);

    engine_config.noDevice = MA_TRUE;
    engine_config.channels = 2;
    engine_config.sampleRate = 48000;
    CHECK(ma_engine_init(&engine_config, &engine) == MA_SUCCESS);
    CHECK(ma_waveform_init(&waveform_config, &waveform) == MA_SUCCESS);
    CHECK(ma_sound_init_from_data_source(&engine, &waveform, 0, NULL, &sound) == MA_SUCCESS);
    CHECK(ma_sound_start(&sound) == MA_SUCCESS);
    CHECK(ma_engine_read_pcm_frames(&engine, frames, 480, &frames_read) == MA_SUCCESS);
    CHECK(frames_read == 480);

    for (i = 0; i < 2 * 480; ++i) {
        if (frames[i] > peak) {
            peak = frames[i];
        }
    }
    CHECK(peak > 0.1f && peak <= 1.0f);

    ma_sound_uninit(&sound);
    ma_waveform_uninit(&waveform);
    ma_engine_uninit(&engine);
    return 0;
}
