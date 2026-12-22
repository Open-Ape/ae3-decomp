#include "common.h"

typedef struct {
    s32 a, b, c, d;
} Quad00284230;

extern Quad00284230 D_00649DD0;
extern u8 *D_00649DC0;

void func_00284230(Quad00284230 *src) {
    D_00649DD0 = *src;
#ifdef VERSION_SCPS_15096
    *(s64 *)(D_00649DC0 + 0x360) = 0;
#else
    *(s64 *)(D_00649DC0 + 0x370) = 0;
#endif
}
