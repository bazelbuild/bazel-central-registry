#include <stdio.h>
#include <string.h>

#include <ldap.h>

int main(void) {
    LDAP *ld = NULL;
    int demand = LDAP_OPT_X_TLS_DEMAND, got = -1, client = 0, rc;
    char *package = NULL;

    if (ldap_initialize(&ld, "ldaps://ldap.example.net") != LDAP_SUCCESS || ld == NULL) {
        fputs("FAIL: ldap_initialize\n", stderr);
        return 1;
    }
    rc = ldap_set_option(ld, LDAP_OPT_X_TLS_REQUIRE_CERT, &demand);
#if EXPECT_OPENSSL
    if (rc != LDAP_OPT_SUCCESS ||
        ldap_get_option(ld, LDAP_OPT_X_TLS_REQUIRE_CERT, &got) != LDAP_OPT_SUCCESS ||
        got != LDAP_OPT_X_TLS_DEMAND) {
        fputs("FAIL: LDAP_OPT_X_TLS_REQUIRE_CERT did not read back as set\n", stderr);
        return 1;
    }
    /* The option above is only stored; this one has the TLS library build a client context. */
    if (ldap_set_option(ld, LDAP_OPT_X_TLS_NEWCTX, &client) != LDAP_OPT_SUCCESS) {
        fputs("FAIL: LDAP_OPT_X_TLS_NEWCTX could not build a client TLS context\n", stderr);
        return 1;
    }
    if (ldap_get_option(ld, LDAP_OPT_X_TLS_PACKAGE, &package) != LDAP_OPT_SUCCESS ||
        package == NULL || strcmp(package, "OpenSSL") != 0) {
        fprintf(stderr, "FAIL: LDAP_OPT_X_TLS_PACKAGE is %s, not OpenSSL\n",
                package ? package : "unset");
        return 1;
    }
    ldap_memfree(package);
#else
    if (rc != LDAP_OPT_ERROR) {
        fputs("FAIL: a TLS option was accepted with @openldap//:tls=no\n", stderr);
        return 1;
    }
    (void)got;
    (void)client;
    (void)package;
#endif
    if (ldap_unbind_ext_s(ld, NULL, NULL) != LDAP_SUCCESS) {
        fputs("FAIL: ldap_unbind_ext_s\n", stderr);
        return 1;
    }
    puts("TLS options OK");
    return 0;
}
