/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"

typedef struct { s32 id; u8 pad[0xC]; } E;
typedef struct { E *begin; E *end; } V;
s32 func_0022827C(s32);
s32 func_00228B08(E *);

s32 func_00228F8C(V *v, s32 key) {
    s32 id = func_0022827C(key);
    u32 i = 0;
    E *e;
loop:
    if (!(i < (u32)(v->end - v->begin))) {
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        return -1;
    }
    e = &v->begin[i];
    i++;
    if (e->id != id) {
        goto loop;
    }
    return func_00228B08(e);
}
