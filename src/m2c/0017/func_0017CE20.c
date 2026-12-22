#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A7E8();               /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A7730;

typedef struct {
    s32 a;
    s32 b;
} Pair_17CE20;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 i;
    s32 h;
    Pair_17CE20 *e;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7730;
    h = func_0028A31C();
    i = 0;
loop:
    e = (Pair_17CE20 *)((u8 *)arg0 + 0x2C) + i;
    i++;
    if (e->b >= 0) {
        func_0028A7E8(h, e->b, e->a);
    }
    if (i < 2) {
        goto loop;
    }
    if (M2C_FIELD(arg0, s32 *, 0x2C) != 0) {
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x2C));
    }
    if (release)
        func_0041A3B0(arg0);
}

void func_0017CD08(void *arg0) {
    destroy(arg0, 0);
}

void func_0017CD94(void *arg0) {
    destroy(arg0, 0);
}

void func_0017CE20(void *arg0) {
    destroy(arg0, 1);
}
