#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Clears the first matching projectile slot and decrements the count on landing, returning zero if no slot matches. */
s32 GroundGenerator_removeThrownEnemy(void *arg0, s32 arg1) {
    s32 i;
    s32 *p;
    s32 n;

    i = 0;
    p = (s32 *)arg0;
    do {
        if (p[0x8D4 / 4] == arg1) {
            n = M2C_FIELD(arg0, s32 *, 0x8D0);
            p[0x8D4 / 4] = 0;
            M2C_FIELD(arg0, s32 *, 0x8D0) = n - 1;
            return 1;
        }
        i++;
        p++;
    } while (i < 16);
    return 0;
}
