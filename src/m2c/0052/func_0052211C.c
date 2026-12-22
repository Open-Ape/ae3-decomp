#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B8B0();                       /* extern */
extern M2C_UNK D_006EE7E8;

/* HAND */
typedef struct {
    void *vt;
    s32 a;
    s32 b;
    s32 c;
} Elem522;

typedef struct {
    Elem522 *elems;
    s32 count;
    s16 *idx;
    s32 d;
} Pool522;

void func_0052211C(Pool522 *arg0, s32 arg1) {
    Elem522 *e;
    s16 *p;
    s32 i;
    s32 j;

    arg0->count = arg1;
    arg0->elems = (Elem522 *)func_0041B8B0(arg1 * 0x10);
    arg0->idx = (s16 *)func_0041B8B0(arg1 * 2);
    i = 0;
    if (i < arg1) {
        e = arg0->elems;
        do {
            e->a = 0;
            e->b = 0;
            e->vt = &D_006EE7E8;
            i++;
            e++;
        } while (i < arg1);
    }
    j = 0;
    if (j < arg1) {
        p = arg0->idx;
        do {
            *p = j;
            j++;
            p++;
        } while (j < arg1);
    }
    arg0->d = 0;
}
