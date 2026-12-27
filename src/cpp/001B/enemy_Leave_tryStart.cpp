#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    /* matching device: interleave the replacement Y word with the original X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

/* matching device: extract the low word without conversion. */
static inline f32 LaneX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* The name, body pointer and height offset are inferred from the two copies and Y update. */
typedef struct { v4si a, b; } Name;
typedef struct { f32 x, y, z, w; } Result;
typedef struct { u8 pad[0x40]; v4si q40; } Body;
typedef struct { u8 pad[4]; Body *body; u8 pad2[4]; f32 hC; s32 h10; u8 pad3[0xC]; v4si q20; } State;

extern "C" {
extern Name D_006D53E0;
Result *effects_playAt(Result *, Name *, v4si);

/* Starts the action in which an enemy sinks into the water: makes a splash and remembers how deep it has to go. */
s32 enemy_Leave_tryStart(State *p) {
    struct { Result out; Name arg, n; } buf;
    /* matching device: keep the caller in a saved register before setting up the result. */
    State *self = p;
    asm("" : "+r"(self));
    Result *r = &buf.out;

    Name *q = &buf.arg;
    /* matching device: hold the two name halves in t5 and t6 for both copies. */
    register v4si x asm("t5") = D_006D53E0.a;
    /* matching device: retain the second half in t6 until the argument copy. */
    register v4si y asm("t6") = D_006D53E0.b;
    asm("" : "+r"(y));
    /* matching device: pair the stores and finish the local name before the argument. */
    asm("sq %2,%0\n\tsq %3,%1" : "=m"(buf.n.a), "=m"(buf.n.b) : "r"(x), "r"(y));
    Body *body;
    /* matching device: finish the name before copying its two halves into the argument. */
    asm("" : "+r"(x) : "m"(buf.n));
    /* matching device: schedule the second half before the body load. */
    asm("sq %1,%0" : "=m"(buf.arg.b) : "r"(y));
    body = self->body;
    buf.arg.a = x;
    effects_playAt(r, q, body->q40);
    v4si v = self->body->q40;
    /* matching device: clear the word between the vector load and the Y extraction. */
    __asm__("sw $0,%0" : "=m"(self->h10));
    self->q20 = SetY(v, LaneX(__builtin_mips5900_prot3w(v)) - self->hC);
    return 1;
}
}
