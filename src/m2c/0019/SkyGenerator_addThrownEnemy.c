#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Records the thrown enemy in the first vacant slot and increments the count, returning zero if all 16 slots are
 * occupied. */
s32 SkyGenerator_addThrownEnemy(void *arg0, s32 arg1) {
    s32 i;
    s32 *p;
    s32 n;

    i = 0;
    p = arg0;
    do {
        if (p[0x82C / 4] == 0) {
            n = M2C_FIELD(arg0, s32 *, 0x828);
            p[0x82C / 4] = arg1;
            M2C_FIELD(arg0, s32 *, 0x828) = n + 1;
            return 1;
        }
        i++;
        p++;
    } while (i < 16);
    return 0;
}
