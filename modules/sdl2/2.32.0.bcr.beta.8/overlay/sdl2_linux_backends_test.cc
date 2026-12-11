#include <stdio.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include "SDL.h"

static int in_list(const char* list, const char* name) {
  size_t len = strlen(name);
  for (const char* p = list; *p;) {
    const char* end = strchr(p, ',');
    size_t n = end ? (size_t)(end - p) : strlen(p);
    if (n == len && strncmp(p, name, len) == 0)
      return 1;
    if (!end)
      break;
    p = end + 1;
  }
  return 0;
}

static int has_driver(int count, const char* (*get)(int), const char* name, size_t len) {
  for (int i = 0; i < count; ++i) {
    if (strlen(get(i)) == len && strncmp(get(i), name, len) == 0) return 1;
  }
  return 0;
}

// The compiled-in drivers must match the expected list exactly, in both directions.
static int check(const char* kind, int count, const char* (*get)(int), const char* expected) {
  int failures = 0;
  for (int i = 0; i < count; ++i) {
    if (!in_list(expected, get(i))) {
      printf("unexpected %s driver: %s\n", kind, get(i));
      ++failures;
    }
  }
  for (const char* p = expected; *p;) {
    const char* end = strchr(p, ',');
    size_t n = end ? (size_t)(end - p) : strlen(p);
    if (!has_driver(count, get, p, n)) {
      printf("missing %s driver: %.*s\n", kind, (int)n, p);
      ++failures;
    }
    if (!end) break;
    p = end + 1;
  }
  return failures;
}

int main(int argc, char** argv) {
  const char* video = NULL;
  const char* audio = NULL;
  for (int i = 1; i < argc; ++i) {
    if (strncmp(argv[i], "--video=", 8) == 0)
      video = argv[i] + 8;
    if (strncmp(argv[i], "--audio=", 8) == 0)
      audio = argv[i] + 8;
  }
  if (!video || !audio) {
    printf("usage: %s --video=<drivers> --audio=<drivers>\n", argv[0]);
    return 2;
  }

  int num_video = SDL_GetNumVideoDrivers();
  int num_audio = SDL_GetNumAudioDrivers();
  for (int i = 0; i < num_video; ++i)
    printf("video: %s\n", SDL_GetVideoDriver(i));
  for (int i = 0; i < num_audio; ++i)
    printf("audio: %s\n", SDL_GetAudioDriver(i));

  int failures = check("video", num_video, SDL_GetVideoDriver, video);
  failures += check("audio", num_audio, SDL_GetAudioDriver, audio);

  // The dummy driver is only available when selected through the
  // SDL_VIDEODRIVER hint.
  SDL_SetHint(SDL_HINT_VIDEODRIVER, "dummy");
  if (SDL_VideoInit("dummy") != 0) {
    printf("SDL_VideoInit(\"dummy\") failed: %s\n", SDL_GetError());
    ++failures;
  } else {
    SDL_VideoQuit();
  }
  return failures;
}
