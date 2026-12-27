#include "common.h"
#include "m2c_macros.h"

/* Forgets which places of the ranking are new, so that the record screen no longer colours their names; called before
 * the title appears. */
void ApeThrowRanking_clearNewMarks(s32 arg0) {
    s32 var_t6;

    var_t6 = 0;
    do {
        M2C_FIELD((arg0 + var_t6), s8 *, 4) = 0;
        var_t6 += 1;
    } while (var_t6 < 5);
}
