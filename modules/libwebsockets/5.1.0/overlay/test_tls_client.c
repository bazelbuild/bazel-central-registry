// Creates TLS client contexts through the public headers, which must agree with the library on
// the layout of lws_context_creation_info, and checks that destroying them leaves OpenSSL usable.

#include <libwebsockets.h>
#include <openssl/evp.h>
#include <string.h>

#if !defined(LWS_WITH_TLS) || !defined(LWS_OPENSSL_SUPPORT) || !defined(LWS_WITH_TLS_KEYLOG)
#error "lws_config.h is missing the TLS configuration"
#endif

static int create_and_destroy(void) {
    struct lws_context_creation_info info;
    struct lws_context *context;
    int layout_matches;

    memset(&info, 0, sizeof(info));
    info.port = CONTEXT_PORT_NO_LISTEN;
    info.options = LWS_SERVER_OPTION_DO_SSL_GLOBAL_INIT;
    info.client_ssl_cipher_list = "HIGH";
    info.user = &info;

    context = lws_create_context(&info);
    if (!context) {
        return 1;
    }
    layout_matches = lws_context_user(context) == &info;
    lws_context_destroy(context);
    return !layout_matches;
}

int main(void) {
    unsigned char digest[EVP_MAX_MD_SIZE];

    if (create_and_destroy()) {
        return 1;
    }
    if (!EVP_Digest("lws", 3, digest, NULL, EVP_sha256(), NULL)) {
        return 2;
    }
    if (create_and_destroy()) {
        return 3;
    }
    return 0;
}
