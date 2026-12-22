#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

#ifdef VERSION_SCPS_15096
typedef struct { u8 pad[0xE0]; u8 aF0[0x2C]; s32 h114; s32 h118; } X;
#else
typedef struct { u8 pad[0xF0]; u8 aF0[0x24]; s32 h114; s32 h118; } X;
#endif
typedef struct { u8 pad[0x18]; X *x; } S;
s32 func_001E3EC4(void *);

/* matching device: low word of a quadword (sll x,x,0) */
static inline s32 LowW(v4si v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

void func_001E7708(S *p, v4si v) {
    if (func_001E3EC4(p->x->aF0) == 0) {
        X *x = p->x;
        s32 a = LowW(__builtin_mips5900_prot3w(v));
        s32 b = LowW(v);
        x->h114 = b;
        x->h118 = a;
    }
}
