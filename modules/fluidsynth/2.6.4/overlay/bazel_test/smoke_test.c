#include <fluidsynth.h>

int main(void)
{
    int major, minor, micro;
    float left[64], right[64];

    fluid_version(&major, &minor, &micro);
    if (major != FLUIDSYNTH_VERSION_MAJOR || minor != FLUIDSYNTH_VERSION_MINOR
        || micro != FLUIDSYNTH_VERSION_MICRO) {
        return 1;
    }

    fluid_settings_t *settings = new_fluid_settings();
    if (settings == NULL) {
        return 1;
    }

    fluid_synth_t *synth = new_fluid_synth(settings);
    if (synth == NULL) {
        delete_fluid_settings(settings);
        return 1;
    }

    int result = fluid_synth_write_float(synth, 64, left, 0, 1, right, 0, 1);
    delete_fluid_synth(synth);
    delete_fluid_settings(settings);
    return result == FLUID_OK ? 0 : 1;
}
