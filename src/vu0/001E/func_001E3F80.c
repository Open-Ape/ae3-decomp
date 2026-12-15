#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

typedef struct { u8 pad[0x274]; s32 f274; } T;
typedef struct { u8 pad[0x18]; T *f18; } S;
s32 func_0037052C(s32);
s32 func_003704E8(s32);
v4sf func_001E39C4(s32);

v4sf func_001E3F80(S *p) {
    v4sf r;
    if ((u8)func_0037052C(p->f18->f274)) {
        r = func_001E39C4(func_003704E8(p->f18->f274));
    } else {
        r = vz;
    }
    return r;
}
