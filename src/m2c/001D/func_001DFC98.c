#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);                                  /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern void *D_0063F8E0;

typedef struct { s32 *begin; s32 *end; s32 *cap; } Vec_1DFC98;
typedef struct { u8 pad[0x14]; Vec_1DFC98 vec; } Obj_1DFC98;

static inline void destroy_1DFC98(s32 *p, s32 *e) {
    for (; p != e; p++) {
    }
}

static inline void dealloc_1DFC98(s32 *p, s32 n) {
    if (n != 0) {
        free((s32)p);
    }
}

static inline void base_dtor_1DFC98(Vec_1DFC98 *v) {
    dealloc_1DFC98(v->begin, v->cap - v->begin);
}

static inline void vec_dtor_1DFC98(Vec_1DFC98 *v) {
    s32 *e = v->end;
    destroy_1DFC98(v->begin, e);
    base_dtor_1DFC98(v);
}

void func_001DFC98(void) {
    void *var_s0;
    s32 temp_a0_2;

    var_s0 = D_0063F8E0;
    if (var_s0 != NULL) {
        s32 *e = ((Obj_1DFC98 *)var_s0)->vec.end;
        Vec_1DFC98 *v = &((Obj_1DFC98 *)var_s0)->vec;
        destroy_1DFC98(((Obj_1DFC98 *)var_s0)->vec.begin, e);
        base_dtor_1DFC98(v);
        temp_a0_2 = M2C_FIELD(var_s0, s32 *, 8);
        if (((s32) (M2C_FIELD(var_s0, s32 *, 0x10) - temp_a0_2) >> 1) != 0) {
            free(temp_a0_2);
        }
        func_0041A3B0(var_s0);
    }
    D_0063F8E0 = NULL;
}
