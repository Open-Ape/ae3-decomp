#include "common.h"

/* Each assignment copies two consecutive quadwords. */
typedef struct { u128 lo, hi; } Pair;

extern Pair D_00697010, D_00697030;
extern Pair D_007095F0, D_00709610;
extern f32 D_0074193C, D_00741940;
f32 fastCos(f32);

/* Sets up the scope and radar camera names and the 15- and 26-degree thresholds for detecting movement toward the
 * camera at startup. */
void playerCamera_initStatics(s32 a, s32 b)
{
    if (((b ^ 0xFFFF) | (a ^ 1)) == 0) {
        Pair *dest = &D_00697010;
        *dest = D_007095F0;
        D_00697030 = D_00709610;
        D_0074193C = -fastCos(0.261799335f);
        D_00741940 = -fastCos(0.453785539f);
    }
}
