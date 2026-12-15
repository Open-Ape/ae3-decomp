#include "common.h"

typedef struct { u8 pad[0x74]; u8 f74; u8 pad75[0x6F]; u8 fE4; } G_26F8D8;
typedef struct { s32 f0; s32 f4; f32 f8; } S_26F8D8;
extern G_26F8D8 D_00649730;
extern f32 D_00635488;

s32 func_0026F8D8(S_26F8D8 *p) {
    f32 k = D_00635488 * 30.0f;
    register s32 n asm("$2") = D_00649730.f74 != 0; /* matching device: register pin */
    if (D_00649730.fE4) {
        n++;
    }
    p->f4 += n;
    p->f8 += k;
    return n;
}
