#define main longpath_main
#include "Project/GNU/Library/test/Source/longpath.cpp"
#undef main

// longpath.cpp takes its scratch directory as an argument.
int main(int, char* argv[]) {
    char* args[] = {argv[0], std::getenv("TEST_TMPDIR"), nullptr};
    return longpath_main(2, args);
}
