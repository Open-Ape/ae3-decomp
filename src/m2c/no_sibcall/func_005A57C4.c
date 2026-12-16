/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the low lane before replacing the vtable. */
static inline s32 LowW(v4si v) { s32 r; __asm__("sll %0,%1,0" : "=&r"(r) : "r"(v) : "memory"); return r; }

/* matching device: tie the packed low pair to its vector input. */
static inline v4si SetY(v4si v, s32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "0"(v) : "memory");
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

void func_00351358(void *);
void _ZdlPv(void *);
extern char D_006B3378[];
extern char D_006B1BC0[];

typedef struct {
    u8 pad[0x260];
    v4si vel;
} Body;

typedef struct {
    s32 vt;
    u8 pad4[0x1C];
    Body *body;
} Object;

/* matching device: inline the shared cleanup in both variants. */
static inline __attribute__((always_inline)) void destroy(Object *self, int release)
{
    v4si zero = (v4si)(__int128_t)0;
    Body *b;
    self->vt = (s32)D_006B3378;
    b = self->body;
    {
        s32 y = LowW(__builtin_mips5900_prot3w(b->vel));
        self->vt = (s32)D_006B1BC0;
        b->vel = SetY(zero, y);
    }
    func_00351358(self);
    if (release)
        _ZdlPv(self);
}

void func_005A57C4(Object *self) { destroy(self, 1); }
