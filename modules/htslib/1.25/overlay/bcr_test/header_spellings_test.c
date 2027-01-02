/* Both spellings of the same public header are the contract under test: upstream's own programs
   write "htslib/NAME.h", and consumers commonly write <htslib/NAME.h>. */
#include <stdio.h>

#include <htslib/hts.h>
#include "htslib/hts.h"

int main(void) {
    printf("header spellings OK: <htslib/hts.h> and \"htslib/hts.h\" both resolve (htslib %s)\n",
           hts_version());
    return 0;
}
