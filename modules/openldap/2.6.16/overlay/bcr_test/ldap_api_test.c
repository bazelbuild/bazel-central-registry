#include <stdio.h>
#include <string.h>

#include <ldap.h>

/* Nothing here touches the network: ldap_initialize opens no connection. */

static int handle(void) {
    LDAP *ld = NULL;
    char *uri = NULL;
    int version = LDAP_VERSION3, got = 0;

    if (ldap_initialize(&ld, "ldap://ldap.example.net:6666") != LDAP_SUCCESS || ld == NULL) {
        fputs("FAIL: ldap_initialize\n", stderr);
        return 1;
    }
    if (ldap_get_option(ld, LDAP_OPT_URI, &uri) != LDAP_OPT_SUCCESS || uri == NULL ||
        strcmp(uri, "ldap://ldap.example.net:6666") != 0) {
        fprintf(stderr, "FAIL: LDAP_OPT_URI is %s\n", uri ? uri : "unset");
        return 1;
    }
    ldap_memfree(uri);
    if (ldap_set_option(ld, LDAP_OPT_PROTOCOL_VERSION, &version) != LDAP_OPT_SUCCESS ||
        ldap_get_option(ld, LDAP_OPT_PROTOCOL_VERSION, &got) != LDAP_OPT_SUCCESS ||
        got != LDAP_VERSION3) {
        fputs("FAIL: LDAP_OPT_PROTOCOL_VERSION did not read back as set\n", stderr);
        return 1;
    }
    if (ldap_unbind_ext_s(ld, NULL, NULL) != LDAP_SUCCESS) {
        fputs("FAIL: ldap_unbind_ext_s\n", stderr);
        return 1;
    }
    return 0;
}

/* An example of RFC 4516 section 4. */
static int url(void) {
    LDAPURLDesc *lud = NULL;
    int failed;

    if (ldap_url_parse("ldap://ldap1.example.net:6666/o=University%20of%20Michigan,c=US"
                       "??sub?(cn=Babs%20Jensen)",
                       &lud) != LDAP_URL_SUCCESS) {
        fputs("FAIL: ldap_url_parse\n", stderr);
        return 1;
    }
    failed = strcmp(lud->lud_scheme, "ldap") != 0 ||
             strcmp(lud->lud_host, "ldap1.example.net") != 0 || lud->lud_port != 6666 ||
             strcmp(lud->lud_dn, "o=University of Michigan,c=US") != 0 ||
             lud->lud_attrs != NULL || lud->lud_scope != LDAP_SCOPE_SUBTREE ||
             strcmp(lud->lud_filter, "(cn=Babs Jensen)") != 0;
    if (failed) fputs("FAIL: ldap_url_parse split the URL wrongly\n", stderr);
    ldap_free_urldesc(lud);
    return failed;
}

static int dn(void) {
    const char *in = "cn=John Doe+uid=jd,ou=People,dc=example,dc=com";
    LDAPDN dn = NULL;
    char *out = NULL;
    int rdns;

    if (ldap_str2dn(in, &dn, LDAP_DN_FORMAT_LDAPV3) != LDAP_SUCCESS || dn == NULL) {
        fputs("FAIL: ldap_str2dn\n", stderr);
        return 1;
    }
    for (rdns = 0; dn[rdns] != NULL; rdns++) continue;
    if (rdns != 4 || dn[0][0] == NULL || dn[0][1] == NULL || dn[0][2] != NULL) {
        fputs("FAIL: ldap_str2dn did not give four RDNs, the first multi-valued\n", stderr);
        return 1;
    }
    if (ldap_dn2str(dn, &out, LDAP_DN_FORMAT_LDAPV3) != LDAP_SUCCESS || out == NULL ||
        strcmp(out, in) != 0) {
        fprintf(stderr, "FAIL: ldap_dn2str(ldap_str2dn(\"%s\")) is %s\n", in, out ? out : "unset");
        return 1;
    }
    ldap_memfree(out);
    ldap_dnfree(dn);
    return 0;
}

int main(void) {
    if (handle() || url() || dn()) return 1;
    puts("libldap API OK");
    return 0;
}
