/// @file
/// @brief Smoke test for the BIND 9.11 libraries of the Bazel port.
///
/// One or two calls into each of libisc, libdns, libisccfg and libirs, with
/// the headers included the way a consumer includes them. The rdata type and
/// class lookups read the tables lib/dns/gen generates at build time.

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include <dns/fixedname.h>
#include <dns/name.h>
#include <dns/rdataclass.h>
#include <dns/rdatatype.h>
#include <irs/resconf.h>
#include <isc/buffer.h>
#include <isc/mem.h>
#include <isc/net.h>
#include <isc/netaddr.h>
#include <isc/region.h>
#include <isc/result.h>
#include <isc/util.h>
#include <isc/version.h>
#include <isccfg/cfg.h>

/// @brief The number of failed cases.
static int failures = 0;

/// @brief Records the outcome of the case `name`.
static void check(const char *name, int ok) {
	if (ok) {
		printf("[PASS] %s\n", name);
	} else {
		fprintf(stderr, "[FAIL] %s\n", name);
		failures++;
	}
}

/// @brief Looks up the rdata type `text`, returning 0 when it is unknown.
static unsigned int type_from_text(const char *text) {
	isc_textregion_t region;
	dns_rdatatype_t type = 0;

	DE_CONST(text, region.base);
	region.length = strlen(text);
	if (dns_rdatatype_fromtext(&type, &region) != ISC_R_SUCCESS) {
		return (0);
	}
	return (type);
}

/// @brief Looks up the rdata class `text`, returning 0 when it is unknown.
static unsigned int class_from_text(const char *text) {
	isc_textregion_t region;
	dns_rdataclass_t rdclass = 0;

	DE_CONST(text, region.base);
	region.length = strlen(text);
	if (dns_rdataclass_fromtext(&rdclass, &region) != ISC_R_SUCCESS) {
		return (0);
	}
	return (rdclass);
}

int main(void) {
	isc_mem_t *mctx = NULL;
	dns_fixedname_t fixed;
	dns_name_t *name;
	char text[DNS_NAME_FORMATSIZE];
	struct in6_addr in6;
	isc_netaddr_t netaddr;
	isc_buffer_t buffer;
	char address[ISC_NETADDR_FORMATSIZE];
	cfg_parser_t *parser = NULL;
	irs_resconf_t *resconf = NULL;
	char path[1024];
	FILE *file;

	// libisc: the version string version.c compiles in, and a memory context.
	check("isc_version", strcmp(isc_version, "9.11.36") == 0);
	check("isc_mem_create", isc_mem_create(0, 0, &mctx) == ISC_R_SUCCESS);

	// libisc: parse and print an IPv6 address.
	check("inet_pton", inet_pton(AF_INET6, "2001:db8::1", &in6) == 1);
	isc_netaddr_fromin6(&netaddr, &in6);
	isc_buffer_init(&buffer, address, sizeof(address) - 1);
	check("isc_netaddr_totext",
	      isc_netaddr_totext(&netaddr, &buffer) == ISC_R_SUCCESS);
	address[isc_buffer_usedlength(&buffer)] = '\0';
	check("isc_netaddr_text", strcmp(address, "2001:db8::1") == 0);

	// libdns: a name keeps its case and gains the root label.
	name = dns_fixedname_initname(&fixed);
	check("dns_name_fromstring",
	      dns_name_fromstring(name, "WWW.Example.COM", 0, NULL) ==
		      ISC_R_SUCCESS);
	check("dns_name_countlabels", dns_name_countlabels(name) == 4);
	dns_name_format(name, text, sizeof(text));
	check("dns_name_format", strcmp(text, "WWW.Example.COM") == 0);

	// libdns: the generated tables.
	check("dns_rdatatype_aaaa", type_from_text("AAAA") == 28);
	check("dns_rdatatype_dhcid", type_from_text("DHCID") == 49);
	check("dns_rdatatype_unknown", type_from_text("NOSUCHTYPE") == 0);
	check("dns_rdataclass_in", class_from_text("IN") == 1);

	// libisccfg: a parser comes up against the memory context.
	check("cfg_parser_create",
	      cfg_parser_create(mctx, NULL, &parser) == ISC_R_SUCCESS);
	if (parser != NULL) {
		cfg_parser_destroy(&parser);
	}

	// libirs: read a resolv.conf written to the test's scratch directory.
	snprintf(path, sizeof(path), "%s/resolv.conf",
		 getenv("TEST_TMPDIR") != NULL ? getenv("TEST_TMPDIR") : ".");
	file = fopen(path, "w");
	check("resolv_conf_written", file != NULL);
	if (file != NULL) {
		fputs("nameserver 192.0.2.53\nsearch example.com\n", file);
		fclose(file);
	}
	check("irs_resconf_load",
	      irs_resconf_load(mctx, path, &resconf) == ISC_R_SUCCESS);
	if (resconf != NULL) {
		check("irs_resconf_nameservers",
		      !ISC_LIST_EMPTY(*irs_resconf_getnameservers(resconf)));
		irs_resconf_destroy(&resconf);
	}

	isc_mem_destroy(&mctx);
	return (failures == 0 ? 0 : 1);
}
