# Loads configdata/<platform>/configdata.pm, <platform> being
# $OPENSSL_CONFIGDATA_PLATFORM. The stub declares the same package, so
# `use configdata` and -Mconfigdata import from it. See //:configdata.
package configdata;

use strict;
use warnings;
use File::Basename qw(dirname);
use File::Spec;

my $platform = $ENV{OPENSSL_CONFIGDATA_PLATFORM};
die "OPENSSL_CONFIGDATA_PLATFORM must name a directory under configdata/, got '"
    . ($platform // '') . "'\n"
    unless defined $platform && $platform =~ /\A\w+\z/;
# Absolute, because require searches @INC for a relative path.
my $stub = File::Spec->rel2abs("$platform/configdata.pm", dirname(__FILE__));
require $stub;

1;
