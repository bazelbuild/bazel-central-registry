#include <stdio.h>
#include <string.h>

#include <unibilium.h>

int main(void) {
    // Traditional terminfo header, terminal name, columns, and bell string.
    // The test neither invokes tic nor reads the host's terminfo database.
    static const char fixture[] =
        "\x1a\x01\x0a\x00\x00\x00\x01\x00\x02\x00\x02\x00"
        "bcr-smoke\0"
        "\x50\x00"
        "\xff\xff\x00\x00"
        "\a\0";

    FILE *stream = tmpfile();
    if (stream == NULL) {
        perror("tmpfile");
        return 1;
    }
    const size_t size = sizeof fixture - 1;
    if (fwrite(fixture, 1, size, stream) != size || fseek(stream, 0, SEEK_SET) != 0) {
        perror("write terminfo fixture");
        fclose(stream);
        return 1;
    }

    unibi_term *term = unibi_from_fp(stream);
    fclose(stream);
    if (term == NULL) {
        perror("unibi_from_fp");
        return 1;
    }

    const char *bell = unibi_get_str(term, unibi_bell);
    const int ok = unibi_get_num(term, unibi_columns) == 80
        && strcmp(unibi_short_name_num(unibi_columns), "cols") == 0
        && bell != NULL && strcmp(bell, "\a") == 0;
    unibi_destroy(term);
    if (!ok) {
        fputs("Unexpected terminfo capabilities\n", stderr);
        return 1;
    }
    return 0;
}
