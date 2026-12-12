# Generated code. DO NOT EDIT.
#
# Build-time generated files, extracted from configdata.pm:
#   util/dofile.pl templates (template -> output), and
#   scripts that write a file to stdout (output -> script, args, deps; e.g.
#   util/mkerr.pl and crypto/objects/objects.pl on OpenSSL 4.1+), in
#   dependency order. $(SRCDIR)/ marks a source file argument, $(BLDDIR)/
#   another generated file.
# HERMETIC_ENV is the environment every generator runs with.

DOFILE_HDR_TEMPLATES = {
    "apps/include/app_conf.h.in": "apps/include/app_conf.h",
    "include/crypto/dso_conf.h.in": "include/crypto/dso_conf.h",
    "include/crypto/ec_params.h.in": "include/crypto/ec_params.h",
    "include/crypto/rsa_params.h.in": "include/crypto/rsa_params.h",
    "include/openssl/asn1.h.in": "include/openssl/asn1.h",
    "include/openssl/asn1t.h.in": "include/openssl/asn1t.h",
    "include/openssl/bio.h.in": "include/openssl/bio.h",
    "include/openssl/cmp.h.in": "include/openssl/cmp.h",
    "include/openssl/cms.h.in": "include/openssl/cms.h",
    "include/openssl/comp.h.in": "include/openssl/comp.h",
    "include/openssl/conf.h.in": "include/openssl/conf.h",
    "include/openssl/configuration.h.in": "include/openssl/configuration.h",
    "include/openssl/core_names.h.in": "include/openssl/core_names.h",
    "include/openssl/crmf.h.in": "include/openssl/crmf.h",
    "include/openssl/crypto.h.in": "include/openssl/crypto.h",
    "include/openssl/ct.h.in": "include/openssl/ct.h",
    "include/openssl/err.h.in": "include/openssl/err.h",
    "include/openssl/ess.h.in": "include/openssl/ess.h",
    "include/openssl/fipskey.h.in": "include/openssl/fipskey.h",
    "include/openssl/lhash.h.in": "include/openssl/lhash.h",
    "include/openssl/ocsp.h.in": "include/openssl/ocsp.h",
    "include/openssl/opensslv.h.in": "include/openssl/opensslv.h",
    "include/openssl/pkcs12.h.in": "include/openssl/pkcs12.h",
    "include/openssl/pkcs7.h.in": "include/openssl/pkcs7.h",
    "include/openssl/safestack.h.in": "include/openssl/safestack.h",
    "include/openssl/srp.h.in": "include/openssl/srp.h",
    "include/openssl/ssl.h.in": "include/openssl/ssl.h",
    "include/openssl/ui.h.in": "include/openssl/ui.h",
    "include/openssl/x509.h.in": "include/openssl/x509.h",
    "include/openssl/x509_acert.h.in": "include/openssl/x509_acert.h",
    "include/openssl/x509_vfy.h.in": "include/openssl/x509_vfy.h",
    "include/openssl/x509v3.h.in": "include/openssl/x509v3.h",
    "providers/common/include/prov/der_digests.h.in": "providers/common/include/prov/der_digests.h",
    "providers/common/include/prov/der_dsa.h.in": "providers/common/include/prov/der_dsa.h",
    "providers/common/include/prov/der_ec.h.in": "providers/common/include/prov/der_ec.h",
    "providers/common/include/prov/der_ecx.h.in": "providers/common/include/prov/der_ecx.h",
    "providers/common/include/prov/der_hkdf.h.in": "providers/common/include/prov/der_hkdf.h",
    "providers/common/include/prov/der_ml_dsa.h.in": "providers/common/include/prov/der_ml_dsa.h",
    "providers/common/include/prov/der_rsa.h.in": "providers/common/include/prov/der_rsa.h",
    "providers/common/include/prov/der_slh_dsa.h.in": "providers/common/include/prov/der_slh_dsa.h",
    "providers/common/include/prov/der_sm2.h.in": "providers/common/include/prov/der_sm2.h",
    "providers/common/include/prov/der_wrap.h.in": "providers/common/include/prov/der_wrap.h",
    "providers/implementations/asymciphers/rsa_enc.inc.in": "providers/implementations/asymciphers/rsa_enc.inc",
    "providers/implementations/asymciphers/sm2_enc.inc.in": "providers/implementations/asymciphers/sm2_enc.inc",
    "providers/implementations/ciphers/cipher_aes_cbc_hmac_sha.inc.in": "providers/implementations/ciphers/cipher_aes_cbc_hmac_sha.inc",
    "providers/implementations/ciphers/cipher_aes_cbc_hmac_sha_etm.inc.in": "providers/implementations/ciphers/cipher_aes_cbc_hmac_sha_etm.inc",
    "providers/implementations/ciphers/cipher_aes_gcm_siv.inc.in": "providers/implementations/ciphers/cipher_aes_gcm_siv.inc",
    "providers/implementations/ciphers/cipher_aes_ocb.inc.in": "providers/implementations/ciphers/cipher_aes_ocb.inc",
    "providers/implementations/ciphers/cipher_aes_siv.inc.in": "providers/implementations/ciphers/cipher_aes_siv.inc",
    "providers/implementations/ciphers/cipher_aes_wrp.inc.in": "providers/implementations/ciphers/cipher_aes_wrp.inc",
    "providers/implementations/ciphers/cipher_aes_xts.inc.in": "providers/implementations/ciphers/cipher_aes_xts.inc",
    "providers/implementations/ciphers/cipher_chacha20.inc.in": "providers/implementations/ciphers/cipher_chacha20.inc",
    "providers/implementations/ciphers/cipher_chacha20_poly1305.inc.in": "providers/implementations/ciphers/cipher_chacha20_poly1305.inc",
    "providers/implementations/ciphers/cipher_cts.inc.in": "providers/implementations/ciphers/cipher_cts.inc",
    "providers/implementations/ciphers/cipher_des.inc.in": "providers/implementations/ciphers/cipher_des.inc",
    "providers/implementations/ciphers/cipher_null.inc.in": "providers/implementations/ciphers/cipher_null.inc",
    "providers/implementations/ciphers/cipher_rc2.inc.in": "providers/implementations/ciphers/cipher_rc2.inc",
    "providers/implementations/ciphers/cipher_rc4_hmac_md5.inc.in": "providers/implementations/ciphers/cipher_rc4_hmac_md5.inc",
    "providers/implementations/ciphers/cipher_rc5.inc.in": "providers/implementations/ciphers/cipher_rc5.inc",
    "providers/implementations/ciphers/cipher_sm4_xts.inc.in": "providers/implementations/ciphers/cipher_sm4_xts.inc",
    "providers/implementations/ciphers/cipher_tdes.inc.in": "providers/implementations/ciphers/cipher_tdes.inc",
    "providers/implementations/ciphers/ciphercommon.inc.in": "providers/implementations/ciphers/ciphercommon.inc",
    "providers/implementations/ciphers/ciphercommon_ccm.inc.in": "providers/implementations/ciphers/ciphercommon_ccm.inc",
    "providers/implementations/ciphers/ciphercommon_gcm.inc.in": "providers/implementations/ciphers/ciphercommon_gcm.inc",
    "providers/implementations/digests/blake2_prov.inc.in": "providers/implementations/digests/blake2_prov.inc",
    "providers/implementations/digests/cshake_prov.inc.in": "providers/implementations/digests/cshake_prov.inc",
    "providers/implementations/digests/digestcommon.inc.in": "providers/implementations/digests/digestcommon.inc",
    "providers/implementations/digests/mdc2_prov.inc.in": "providers/implementations/digests/mdc2_prov.inc",
    "providers/implementations/digests/ml_dsa_mu_prov.inc.in": "providers/implementations/digests/ml_dsa_mu_prov.inc",
    "providers/implementations/digests/sha2_prov.inc.in": "providers/implementations/digests/sha2_prov.inc",
    "providers/implementations/digests/sha3_prov.inc.in": "providers/implementations/digests/sha3_prov.inc",
    "providers/implementations/encode_decode/decode_der2key.inc.in": "providers/implementations/encode_decode/decode_der2key.inc",
    "providers/implementations/encode_decode/decode_epki2pki.inc.in": "providers/implementations/encode_decode/decode_epki2pki.inc",
    "providers/implementations/encode_decode/decode_pem2der.inc.in": "providers/implementations/encode_decode/decode_pem2der.inc",
    "providers/implementations/encode_decode/decode_pvk2key.inc.in": "providers/implementations/encode_decode/decode_pvk2key.inc",
    "providers/implementations/encode_decode/decode_spki2typespki.inc.in": "providers/implementations/encode_decode/decode_spki2typespki.inc",
    "providers/implementations/encode_decode/encode_key2any.inc.in": "providers/implementations/encode_decode/encode_key2any.inc",
    "providers/implementations/encode_decode/encode_key2ms.inc.in": "providers/implementations/encode_decode/encode_key2ms.inc",
    "providers/implementations/exchange/dh_exch.inc.in": "providers/implementations/exchange/dh_exch.inc",
    "providers/implementations/exchange/ecdh_exch.inc.in": "providers/implementations/exchange/ecdh_exch.inc",
    "providers/implementations/exchange/ecx_exch.inc.in": "providers/implementations/exchange/ecx_exch.inc",
    "providers/implementations/include/prov/blake2_params.inc.in": "providers/implementations/include/prov/blake2_params.inc",
    "providers/implementations/kdfs/argon2.inc.in": "providers/implementations/kdfs/argon2.inc",
    "providers/implementations/kdfs/hkdf.inc.in": "providers/implementations/kdfs/hkdf.inc",
    "providers/implementations/kdfs/hmacdrbg_kdf.inc.in": "providers/implementations/kdfs/hmacdrbg_kdf.inc",
    "providers/implementations/kdfs/ikev2kdf.inc.in": "providers/implementations/kdfs/ikev2kdf.inc",
    "providers/implementations/kdfs/kbkdf.inc.in": "providers/implementations/kdfs/kbkdf.inc",
    "providers/implementations/kdfs/krb5kdf.inc.in": "providers/implementations/kdfs/krb5kdf.inc",
    "providers/implementations/kdfs/pbkdf1.inc.in": "providers/implementations/kdfs/pbkdf1.inc",
    "providers/implementations/kdfs/pbkdf2.inc.in": "providers/implementations/kdfs/pbkdf2.inc",
    "providers/implementations/kdfs/pkcs12kdf.inc.in": "providers/implementations/kdfs/pkcs12kdf.inc",
    "providers/implementations/kdfs/pvkkdf.inc.in": "providers/implementations/kdfs/pvkkdf.inc",
    "providers/implementations/kdfs/scrypt.inc.in": "providers/implementations/kdfs/scrypt.inc",
    "providers/implementations/kdfs/snmpkdf.inc.in": "providers/implementations/kdfs/snmpkdf.inc",
    "providers/implementations/kdfs/srtpkdf.inc.in": "providers/implementations/kdfs/srtpkdf.inc",
    "providers/implementations/kdfs/sshkdf.inc.in": "providers/implementations/kdfs/sshkdf.inc",
    "providers/implementations/kdfs/sskdf.inc.in": "providers/implementations/kdfs/sskdf.inc",
    "providers/implementations/kdfs/tls1_prf.inc.in": "providers/implementations/kdfs/tls1_prf.inc",
    "providers/implementations/kdfs/x942kdf.inc.in": "providers/implementations/kdfs/x942kdf.inc",
    "providers/implementations/kdfs/x963kdf.inc.in": "providers/implementations/kdfs/x963kdf.inc",
    "providers/implementations/kem/ec_kem.inc.in": "providers/implementations/kem/ec_kem.inc",
    "providers/implementations/kem/ecx_kem.inc.in": "providers/implementations/kem/ecx_kem.inc",
    "providers/implementations/kem/ml_kem_kem.inc.in": "providers/implementations/kem/ml_kem_kem.inc",
    "providers/implementations/kem/mlx_kem.inc.in": "providers/implementations/kem/mlx_kem.inc",
    "providers/implementations/kem/rsa_kem.inc.in": "providers/implementations/kem/rsa_kem.inc",
    "providers/implementations/keymgmt/dh_kmgmt.inc.in": "providers/implementations/keymgmt/dh_kmgmt.inc",
    "providers/implementations/keymgmt/dsa_kmgmt.inc.in": "providers/implementations/keymgmt/dsa_kmgmt.inc",
    "providers/implementations/keymgmt/ecx_kmgmt.inc.in": "providers/implementations/keymgmt/ecx_kmgmt.inc",
    "providers/implementations/keymgmt/keymgmtcommon.inc.in": "providers/implementations/keymgmt/keymgmtcommon.inc",
    "providers/implementations/keymgmt/lms_kmgmt.inc.in": "providers/implementations/keymgmt/lms_kmgmt.inc",
    "providers/implementations/keymgmt/mac_legacy_kmgmt.inc.in": "providers/implementations/keymgmt/mac_legacy_kmgmt.inc",
    "providers/implementations/keymgmt/ml_dsa_kmgmt.inc.in": "providers/implementations/keymgmt/ml_dsa_kmgmt.inc",
    "providers/implementations/keymgmt/ml_kem_kmgmt.inc.in": "providers/implementations/keymgmt/ml_kem_kmgmt.inc",
    "providers/implementations/keymgmt/mlx_kmgmt.inc.in": "providers/implementations/keymgmt/mlx_kmgmt.inc",
    "providers/implementations/keymgmt/slh_dsa_kmgmt.inc.in": "providers/implementations/keymgmt/slh_dsa_kmgmt.inc",
    "providers/implementations/keymgmt/template_kmgmt.inc.in": "providers/implementations/keymgmt/template_kmgmt.inc",
    "providers/implementations/macs/cmac_prov.inc.in": "providers/implementations/macs/cmac_prov.inc",
    "providers/implementations/macs/gmac_prov.inc.in": "providers/implementations/macs/gmac_prov.inc",
    "providers/implementations/macs/hmac_prov.inc.in": "providers/implementations/macs/hmac_prov.inc",
    "providers/implementations/macs/kmac_prov.inc.in": "providers/implementations/macs/kmac_prov.inc",
    "providers/implementations/macs/poly1305_prov.inc.in": "providers/implementations/macs/poly1305_prov.inc",
    "providers/implementations/macs/siphash_prov.inc.in": "providers/implementations/macs/siphash_prov.inc",
    "providers/implementations/rands/drbg_ctr.inc.in": "providers/implementations/rands/drbg_ctr.inc",
    "providers/implementations/rands/drbg_hash.inc.in": "providers/implementations/rands/drbg_hash.inc",
    "providers/implementations/rands/drbg_hmac.inc.in": "providers/implementations/rands/drbg_hmac.inc",
    "providers/implementations/rands/fips_crng_test.inc.in": "providers/implementations/rands/fips_crng_test.inc",
    "providers/implementations/rands/seed_src.inc.in": "providers/implementations/rands/seed_src.inc",
    "providers/implementations/rands/seed_src_jitter.inc.in": "providers/implementations/rands/seed_src_jitter.inc",
    "providers/implementations/rands/test_rng.inc.in": "providers/implementations/rands/test_rng.inc",
    "providers/implementations/signature/dsa_sig.inc.in": "providers/implementations/signature/dsa_sig.inc",
    "providers/implementations/signature/ecdsa_sig.inc.in": "providers/implementations/signature/ecdsa_sig.inc",
    "providers/implementations/signature/eddsa_sig.inc.in": "providers/implementations/signature/eddsa_sig.inc",
    "providers/implementations/signature/lms_signature.inc.in": "providers/implementations/signature/lms_signature.inc",
    "providers/implementations/signature/mac_legacy_sig.inc.in": "providers/implementations/signature/mac_legacy_sig.inc",
    "providers/implementations/signature/ml_dsa_sig.inc.in": "providers/implementations/signature/ml_dsa_sig.inc",
    "providers/implementations/signature/rsa_sig.inc.in": "providers/implementations/signature/rsa_sig.inc",
    "providers/implementations/signature/slh_dsa_sig.inc.in": "providers/implementations/signature/slh_dsa_sig.inc",
    "providers/implementations/signature/sm2_sig.inc.in": "providers/implementations/signature/sm2_sig.inc",
    "providers/implementations/skeymgmt/generic.inc.in": "providers/implementations/skeymgmt/generic.inc",
    "providers/implementations/storemgmt/file_store.inc.in": "providers/implementations/storemgmt/file_store.inc",
    "providers/implementations/storemgmt/file_store_any2obj.inc.in": "providers/implementations/storemgmt/file_store_any2obj.inc",
    "providers/implementations/storemgmt/winstore_store.inc.in": "providers/implementations/storemgmt/winstore_store.inc"
}

DOFILE_SRC_TEMPLATES = {
    "providers/common/der/der_digests_gen.c.in": "providers/common/der/der_digests_gen.c",
    "providers/common/der/der_dsa_gen.c.in": "providers/common/der/der_dsa_gen.c",
    "providers/common/der/der_ec_gen.c.in": "providers/common/der/der_ec_gen.c",
    "providers/common/der/der_ecx_gen.c.in": "providers/common/der/der_ecx_gen.c",
    "providers/common/der/der_hkdf_gen.c.in": "providers/common/der/der_hkdf_gen.c",
    "providers/common/der/der_ml_dsa_gen.c.in": "providers/common/der/der_ml_dsa_gen.c",
    "providers/common/der/der_rsa_gen.c.in": "providers/common/der/der_rsa_gen.c",
    "providers/common/der/der_slh_dsa_gen.c.in": "providers/common/der/der_slh_dsa_gen.c",
    "providers/common/der/der_sm2_gen.c.in": "providers/common/der/der_sm2_gen.c",
    "providers/common/der/der_wrap_gen.c.in": "providers/common/der/der_wrap_gen.c"
}

STDOUT_SCRIPTS = {
    "crypto/asn1/asn1_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/asn1/asn1_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/asn1/charmap.h": {
        "args": [],
        "deps": [],
        "script": "crypto/asn1/charmap.pl"
    },
    "crypto/async/async_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/async/async_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/bio/bio_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/bio/bio_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/bn/bn_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/bn/bn_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/bn/bn_prime.h": {
        "args": [],
        "deps": [],
        "script": "crypto/bn/bn_prime.pl"
    },
    "crypto/buffer/buf_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/buffer/buf_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/cmp/cmp_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/cmp/cmp_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/cms/cms_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/cms/cms_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/comp/comp_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/comp/comp_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/conf/conf_def.h": {
        "args": [],
        "deps": [],
        "script": "crypto/conf/keysets.pl"
    },
    "crypto/conf/conf_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/conf/conf_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/cpt_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/cpt_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/crmf/crmf_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/crmf/crmf_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ct/ct_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ct/ct_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/dh/dh_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/dh/dh_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/dsa/dsa_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/dsa/dsa_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/dso/dso_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/dso/dso_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ec/ec_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ec/ec_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/encode_decode/decoder_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/encode_decode/decoder_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/encode_decode/encoder_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/encode_decode/encoder_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ess/ess_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ess/ess_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/evp/evp_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/evp/evp_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/http/http_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/http/http_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/obj_mac.h": {
        "args": [
            "-a",
            "$(SRCDIR)/crypto/objects/obj_compat.h",
            "$(SRCDIR)/crypto/objects/objects.txt",
            "$(SRCDIR)/crypto/objects/obj_mac.num"
        ],
        "deps": [
            "crypto/objects/obj_compat.h",
            "crypto/objects/obj_mac.num",
            "crypto/objects/objects.txt"
        ],
        "script": "crypto/objects/objects.pl"
    },
    "crypto/objects/obj_dat.h": {
        "args": [
            "$(BLDDIR)/include/openssl/obj_mac.h"
        ],
        "deps": [
            "include/openssl/obj_mac.h"
        ],
        "script": "crypto/objects/obj_dat.pl"
    },
    "crypto/objects/obj_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/objects/obj_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/objects/obj_xref.h": {
        "args": [
            "$(SRCDIR)/crypto/objects/obj_mac.num",
            "$(SRCDIR)/crypto/objects/obj_xref.txt"
        ],
        "deps": [
            "crypto/objects/obj_mac.num",
            "crypto/objects/obj_xref.txt"
        ],
        "script": "crypto/objects/objxref.pl"
    },
    "crypto/ocsp/ocsp_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ocsp/ocsp_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/pem/pem_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/pem/pem_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/pkcs12/pk12err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/pkcs12/pk12err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/pkcs7/pkcs7err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/pkcs7/pkcs7err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/property/property_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/property/property_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/rand/rand_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/rand/rand_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/rsa/rsa_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/rsa/rsa_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/sm2/sm2_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/sm2/sm2_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ssl_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ssl_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/sslerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/sslerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/store/store_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/store/store_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ts/ts_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ts/ts_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/ui/ui_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/ui/ui_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/x509/v3err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/x509/v3err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "crypto/x509/x509_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "crypto/x509/x509_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/asn1err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/asn1err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/asyncerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/asyncerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/bioerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/bioerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/bnerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/bnerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/buffererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/buffererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/cmperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/cmperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/cmserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/cmserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/comperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/comperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/conferr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/conferr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/crmferr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/crmferr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/cryptoerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/cryptoerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/cterr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/cterr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/decodererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/decodererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/dherr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/dherr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/dsaerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/dsaerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/ecerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/ecerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/encodererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/encodererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/esserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/esserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/evperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/evperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/httperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/httperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/objectserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/objectserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/ocsperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/ocsperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/pemerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/pemerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/pkcs12err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/pkcs12err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/pkcs7err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/pkcs7err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/randerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/randerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/rsaerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/rsaerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/sm2err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/sm2err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/storeerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/storeerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/tserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/tserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/uierr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/uierr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/x509err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/x509err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/crypto/x509v3err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/crypto/x509v3err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/internal/dsoerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/internal/dsoerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/internal/propertyerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/internal/propertyerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/asn1err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/asn1err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/asyncerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/asyncerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/bioerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/bioerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/bnerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/bnerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/buffererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/buffererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/cmperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/cmperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/cmserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/cmserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/comperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/comperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/conferr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/conferr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/crmferr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/crmferr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/cryptoerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/cryptoerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/cterr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/cterr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/decodererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/decodererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/dherr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/dherr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/dsaerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/dsaerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/ecerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/ecerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/encodererr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/encodererr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/esserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/esserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/evperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/evperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/httperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/httperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/objectserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/objectserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/ocsperr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/ocsperr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/pemerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/pemerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/pkcs12err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/pkcs12err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/pkcs7err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/pkcs7err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/proverr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/proverr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/randerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/randerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/rsaerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/rsaerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/sslerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/sslerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/storeerr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/storeerr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/tserr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/tserr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/uierr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/uierr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/x509err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/x509err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "include/openssl/x509v3err.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "include/openssl/x509v3err.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "providers/common/include/prov/proverr.h": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "providers/common/include/prov/proverr.h"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    },
    "providers/common/provider_err.c": {
        "args": [
            "-internal",
            "-conf",
            "$(SRCDIR)/crypto/err/openssl.ec",
            "-emit",
            "providers/common/provider_err.c"
        ],
        "deps": [
            "crypto/err/openssl.ec",
            "crypto/err/openssl.txt"
        ],
        "script": "util/mkerr.pl"
    }
}

HERMETIC_ENV = {
    "SOURCE_DATE_EPOCH": "443779200",
    "OSSL_COPYRIGHT_YEAR": "1984"
}
