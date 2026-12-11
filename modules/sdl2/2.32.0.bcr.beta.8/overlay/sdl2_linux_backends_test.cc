#include <stdio.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include "SDL.h"

static int has_driver(int count, const char* (*get)(int), const char* name) {
  for (int i = 0; i < count; ++i) {
    if (strcmp(get(i), name) == 0) return 1;
  }
  return 0;
}

static int check(const char* kind, int count, const char* (*get)(int), const char* name, int expected) {
  int found = has_driver(count, get, name);
  printf("%s driver %s: %s (expected %s)\n", kind, name, found ? "yes" : "no", expected ? "yes" : "no");
  return found == expected ? 0 : 1;
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  int video = SDL_GetNumVideoDrivers();
  int audio = SDL_GetNumAudioDrivers();
  for (int i = 0; i < video; ++i) printf("video: %s\n", SDL_GetVideoDriver(i));
  for (int i = 0; i < audio; ++i) printf("audio: %s\n", SDL_GetAudioDriver(i));

  int failures = 0;
  failures += check("video", video, SDL_GetVideoDriver, "x11", EXPECT_X11);
  failures += check("video", video, SDL_GetVideoDriver, "wayland", EXPECT_WAYLAND);
  failures += check("video", video, SDL_GetVideoDriver, "dummy", 1);
  failures += check("audio", audio, SDL_GetAudioDriver, "alsa", EXPECT_ALSA);
  failures += check("audio", audio, SDL_GetAudioDriver, "dummy", 1);

  // The dummy driver is only available when selected through the SDL_VIDEODRIVER hint.
  SDL_SetHint(SDL_HINT_VIDEODRIVER, "dummy");
  if (SDL_VideoInit("dummy") != 0) {
    printf("SDL_VideoInit(\"dummy\") failed: %s\n", SDL_GetError());
    ++failures;
  } else {
    SDL_VideoQuit();
  }
  return failures;
}
