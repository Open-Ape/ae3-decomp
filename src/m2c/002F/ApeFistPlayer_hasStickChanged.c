#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Tells whether the push of the first (0) or second (1) analog stick has changed in this picture. */
u8 ApeFistPlayer_hasStickChanged(u8 *arg0, s32 arg1) {
    arg1 += (s32)arg0;
    return *(u8 *)(arg1 + 0x2D48);
}
