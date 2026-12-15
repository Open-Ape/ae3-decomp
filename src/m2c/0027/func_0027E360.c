#include "common.h"
#include "mmi.h"

static inline f32 GetX(u128 v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

extern u128 D_006EDB10;

void func_0027E360(u8 *p, u128 key, u128 val) {
    if (EQ128(key, D_006EDB10) != 0) {
        *(s32 *)(p + 0x118) = (s32)GetX(val);
    }
}
