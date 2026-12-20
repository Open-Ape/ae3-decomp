#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: extract one floating lane with the EE word shift. */
static inline f32 First(s128 v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Layout inferred from the input check, timer and frame count. */
struct Object {
    void *owner;
    u8 active;
    f32 timer;
    s32 frames;
    u8 updated;
    s128 position, target;
};
extern "C" {
extern f32 D_00635488;
extern void *D_0064943C;
s128 func_002544B4(void *);
void func_0039B104(Object *, s32);
s32 func_0039CABC(void *);
void func_0039F5D4(void *);
void func_0039F608(void *);

/* matching device: -fno-cprop-registers keeps the stores based on the saved pointer. */
void func_0039B130(Object *p, s128 target)
{
    void *input = D_0064943C;
    p->target = target;
    p->updated = 1;
    s128 pos = func_002544B4(input);
    p->position = pos;
    f32 x = First(pos);
    f32 y = First((s128)__builtin_mips5900_prot3w((v4si)pos));
    bool inside = x > -0.5f && x < 0.5f && y > -0.8f && y < 0.0f;
    if (inside) {
        if (!p->active) {
            p->timer -= D_00635488;
            if (!p->frames)
                func_0039F5D4(p->owner);
            ++p->frames;
            if (p->timer < 0.0f) {
                func_0039B104(p, 1);
                func_0039F608(p->owner);
            }
        }
    } else if (!func_0039CABC(p->owner)) {
        func_0039B104(p, 0);
    }
}
}
