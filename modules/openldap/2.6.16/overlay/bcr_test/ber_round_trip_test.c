#include <stdio.h>
#include <string.h>

#include <lber.h>

/* X.690 DER of SEQUENCE { INTEGER -12345, OCTET STRING "hello, ldap", OCTET STRING 01 00 02 }. */
static const unsigned char der[] = {
    0x30, 0x16,
    0x02, 0x02, 0xcf, 0xc7,
    0x04, 0x0b, 'h', 'e', 'l', 'l', 'o', ',', ' ', 'l', 'd', 'a', 'p',
    0x04, 0x03, 0x01, 0x00, 0x02,
};

int main(void) {
    struct berval binary = {3, "\x01\x00\x02"};
    struct berval *flat = NULL, *binary_out = NULL;
    BerElement *ber;
    ber_int_t number = 0;
    char *string = NULL;

    ber = ber_alloc_t(LBER_USE_DER);
    if (ber == NULL) {
        fputs("FAIL: ber_alloc_t(LBER_USE_DER)\n", stderr);
        return 1;
    }
    if (ber_printf(ber, "{isO}", (ber_int_t)-12345, "hello, ldap", &binary) == -1) {
        fputs("FAIL: ber_printf\n", stderr);
        return 1;
    }
    if (ber_flatten(ber, &flat) != 0) {
        fputs("FAIL: ber_flatten\n", stderr);
        return 1;
    }
    ber_free(ber, 1);
    if (flat->bv_len != sizeof der || memcmp(flat->bv_val, der, sizeof der) != 0) {
        fprintf(stderr, "FAIL: the encoding (%lu bytes) is not the DER expected (%lu bytes)\n",
                (unsigned long)flat->bv_len, (unsigned long)sizeof der);
        return 1;
    }

    ber = ber_init(flat);
    if (ber == NULL) {
        fputs("FAIL: ber_init\n", stderr);
        return 1;
    }
    if (ber_scanf(ber, "{iaO}", &number, &string, &binary_out) == LBER_ERROR) {
        fputs("FAIL: ber_scanf could not decode the encoding\n", stderr);
        return 1;
    }
    if (number != -12345 || strcmp(string, "hello, ldap") != 0 || binary_out->bv_len != 3 ||
        memcmp(binary_out->bv_val, "\x01\x00\x02", 3) != 0) {
        fputs("FAIL: the decoded values differ from those encoded\n", stderr);
        return 1;
    }
    ber_memfree(string);
    ber_bvfree(binary_out);
    ber_bvfree(flat);
    ber_free(ber, 1);

    puts("BER round trip OK");
    return 0;
}
