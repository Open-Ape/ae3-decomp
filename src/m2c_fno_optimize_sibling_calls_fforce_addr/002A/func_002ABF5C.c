/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { u8 pad[2]; u8 b2; } R;
typedef struct { u8 pad[0x40]; s32 f40; s32 a44[5]; s32 f58; } S;
s32 func_0029157C(void);
s128 func_0038EE1C(s32, s32, s32);

s128 func_002ABF5C(S *p, s32 i) {
    R *r = (R *)func_0029157C();
    if (r->b2 != 0) {
        return func_0038EE1C(p->f58, ((s32 *)p)[i + 24], 4);
    } else {
        return func_0038EE1C(p->f40, p->a44[i], 4);
    }
}
