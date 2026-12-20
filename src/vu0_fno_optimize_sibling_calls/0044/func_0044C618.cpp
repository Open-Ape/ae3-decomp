#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: hold the low pair in t7. */
    register v4si xy asm("t7");
    v4si zw;
    /* matching device: pack the X and Y words first. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the Z and W words separately. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 part[2]; };
struct Matrix { s128 row[4]; };
struct Handle { u8 data[4]; };
struct Lane { s128 *v; s32 index; };
struct Motion {
    f32 y, end, duration, start, height, speed;
};

/* Inferred from the timed effect, matrix lookup and position update. */
struct Object {
    u8 pad[0xDC];
    void *handle;
    u8 gapE0[0x10];
    /* pos and dest are stored as 128-bit integers: a float-vector store has alias set 0 and would make the
       stack stores of the lane descriptor wait in front of the height load. */
    s128 pos;
    u8 gap100[0x20];
    f32 dt;
    s128 dest;
    s128 start;
    u8 gap150[4];
    f32 timer, initial;
    u8 gap15C[0xA4];
    f32 height, duration;
    u8 gap208[12];
    Handle effect;
    u8 gap218[0x368];
    Motion motion;
    s128 velocity;
};
extern "C" {
extern const char D_006B81A0[], D_006B9800[];
f32 func_001044B8(Object *, s32);
s32 func_001651E4(Handle *);
Name func_0035AB88(const char *);
Matrix func_00105710(void *, const char *);
Handle *func_00165578(Handle *, Name *, s128);
f32 func_0044BD5C(s128, s32);
void func_00105E98(Motion *, s32);
void func_0044BDCC(Lane *, s128 *, s32);
s128 func_0044BD80(s128, s32, f32);
void func_001043E8(Object *, s32, s32);

/* matching device: -mvu0-use-vf1-vf31 enables the two vector calculations.
   -fno-optimize-sibling-calls keeps one exit after the state change. */
void func_0044C618(Object *p)
{
    struct { Handle effect; Name name; } local;
    if (func_001044B8(p, 1) > 0.7f) {
        /* matching device: keep the handle in s0 from the first test to the copy. */
        register Handle *effect asm("s0") = &p->effect;
        if (!func_001651E4(effect)) {
            local.name = func_0035AB88(D_006B81A0);
            s128 pos = !p->handle ? Pack(0.0f, 0.0f, 0.0f, 0.0f)
                                  : func_00105710(p->handle, D_006B9800).row[3];
            func_00165578(&local.effect, &local.name, pos);
            *effect = local.effect;
        }
    }
    p->timer += p->dt;
    if (p->timer >= 0.5f) {
        Vec offset = (Vec)Pack(0.0f, 10.0f, 0.0f, 0.0f);
        p->dest = (s128)__builtin_mips5900_vsub(15, (Vec)p->pos, offset, (Vec)p->pos);
        s128 start = p->start;
        p->pos = start;
        Lane source = { &p->start, 1 };
        /* matching device: reuse s0 for the motion block until the lane lookup. */
        register Motion *motion asm("s0") = &p->motion;
        p->motion.end = 0.0f;
        p->motion.start = p->initial;
        p->motion.height = p->height;
        p->motion.y = func_0044BD5C(start, source.index);
        p->motion.duration = p->duration;
        func_00105E98(motion, 2);
        Vec diff = __builtin_mips5900_vsub(15, (Vec)p->dest, (Vec)p->start, (Vec)p->dest);
        p->velocity = (s128)__builtin_mips5900_vmulf(15, diff, 1.0f / p->motion.duration, diff);
        Lane dest;
        func_0044BDCC(&dest, &p->velocity, 1);
        s128 *velocity = dest.v;
        *velocity = func_0044BD80(*velocity, dest.index, p->motion.speed);
        func_001043E8(p, 2, 1);
    }
}
}
