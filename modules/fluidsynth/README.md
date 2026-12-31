# FluidSynth

`@fluidsynth//:fluidsynth` provides the static library on Linux and macOS.
It is intended for embedding, where the application supplies its own audio
output and uses the FluidSynth API for MIDI playback and rendering.

The overlay follows `src/CMakeLists.txt` for the core library sources and
enables native DLS and the C++ OS abstraction with filesystem support. The
public headers are generated from upstream templates. The configuration
omits the CLI, platform audio and MIDI drivers, network server, LADSPA,
libsndfile (including SF3 loading), OpenMP and Signalsmith integration.
