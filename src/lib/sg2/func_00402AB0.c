#include "common.h"

typedef struct { s32 f0; s32 pad[7]; s32 f20; s32 f24; s32 f28; } S2C;
extern S2C D_0074F840[];

static inline S2C *get_ent(s32 i) { return &D_0074F840[i]; }
s32 func_00402AB0(s32 arg0) {
    s32 v = 0;
    if (arg0 >= 0) {
        if (arg0 < 0x20) {
            v = D_0074F840[arg0].f0 != 0;
        }
    }
    return v;
}
