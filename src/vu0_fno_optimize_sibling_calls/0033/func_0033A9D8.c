/* matching device: use VU0 for the offset and -fno-optimize-sibling-calls for the final call. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetW(s128 p, f32 w)
{
    Words hi;
    /* matching device: pack Z with the replacement W. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

static inline Vec SetY(s128 p, f32 y)
{
    Words lo;
    /* matching device: insert the vertical offset. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Field roles inferred from the two endpoints and calls through the first slot. */
typedef struct Callback Callback;
struct Callback { struct { void (*run)(Callback *); } *vt; };
typedef struct {
    void *owner, *object, *item, *effect;
    u8 pad[0x18];
    f32 width, height;
    Callback *callback;
} State;
typedef struct { u8 pad[0x30]; s128 point; } Source;

void func_0031BBF0(void *);
void *func_002689F8(void *);
void func_00285C44(void *, void *, s32, s32);
void func_00246604(void *);
Source *func_0033A430(State *);
void func_00285F58(s128, s128, s32, f32, f32);

void func_0033A9D8(State *self)
{
    if (self->owner) {
        if (self->object)
            func_0031BBF0(self->object);
        if (self->callback)
            self->callback->vt->run(self->callback);
        if (self->effect)
            func_00285C44(func_002689F8(self->owner), self->effect, -1, 0);
        func_00246604(self->item);
        f32 width = self->width;
        if (width > 0.0f) {
            f32 y = -self->height;
            s128 p = func_0033A430(self)->point;
            Vec offset = SetY(0, y);
            Vec end = __builtin_mips5900_vadd(15, (Vec)p, offset, offset);
            func_00285F58(SetW(p, width), SetW((s128)end, width), 0, 1.0f, 1.0f);
        }
    }
}
