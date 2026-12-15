#include "common.h"

typedef struct { u8 pad[8]; u8 vec[4]; s32 *end; s32 *cap; u8 b14; } V;
extern V *D_006490C0;
void func_004F2978(void *, s32 *, s32 *);

void func_00238AE8(s32 x) {
    s32 tmp = x;
    V *v = D_006490C0;
    s32 *e = v->end;
    if (e != v->cap) {
        if (e != NULL) {
            *e = x;
        }
        v->end = e + 1;
    } else {
        func_004F2978(v->vec, e, &tmp);
    }
    v->b14 = 1;
}
