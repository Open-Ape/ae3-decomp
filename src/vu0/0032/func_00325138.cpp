/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 sum;
    /* matching device: take the low word of the summed products. */
    asm("sll %0,%1,0" : "=r"(sum) : "r"(d));
    return sum;
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Matrix {
    u128 r[4];
};

struct Rope {
    u8 pad0[0x10];
    u128 direction;
    f32 speed;
};

struct Registry;

struct RegistryTable {
    u8 pad0[8];
    Rope *(*find)(Registry *, u128);
};

struct Registry {
    RegistryTable *table;
};

struct Actor {
    u8 pad0[0x10];
    f32 speed, speedTarget;
    u8 pad18[8];
    u128 position, positionStart, positionTarget;
    f32 riseSpeed, riseTarget;
    u8 pad58[4];
    f32 height, heightStart, heightTarget;
    u8 pad68[0x1D8];
    f32 fallSpeed, fallTarget;
    u8 pad248[4];
    f32 fall, fallStart, fallEnd;
    u8 pad258[0x220];
    bool dropped;
    u8 pad479[5];
    bool hanging;
    u8 pad47F[0xD];
    s32 flags;
    u8 pad490[0x3A4];
    f32 delay;
    u8 pad838[8];
    s32 mode;
};

struct Action {
    u8 pad0[0x20];
    Actor *actor;
};

extern "C" {
extern Registry *D_00697CF0;
extern u128 D_00709AD0;
void *func_0020BA94();
void *func_0032176C();
void func_0033E304(Actor *);
s32 func_00343800(Actor *);
f32 func_00345160(Actor *);
u128 func_003451A0(Actor *);
s32 func_00350988();
void func_00381810(Rope *);
s32 func_00381900(Rope *, Matrix *);
void func_00441F40(Matrix *);
f32 func_0044C3A8(u128);

/* In the later versions the actor stays on the rope only while func_00350988() is 3. */
#ifdef VERSION_SCPS_15096
#define MAY_HANG true
#else
#define MAY_HANG (func_00350988() == 3)
#endif

/* Slides the actor along the rope and lets go of it at the end or on the ground. */
void func_00325138(Action *self)
{
    Actor *actor = self->actor;
    Rope *rope = D_00697CF0->table->find(D_00697CF0, D_00709AD0);

    if (rope && MAY_HANG) {
        bool release = false;
        if (func_00343800(actor)) {
            release = true;
        } else {
            u128 along = rope->direction;
            u128 facing = func_003451A0(actor);
            f32 speed = func_00345160(actor) * 1.5f;
            if ((actor->flags & 0x1000) || actor->mode == 1 || func_0020BA94() == func_0032176C())
                speed = 0.0f;
            else if (dot((Vec)facing, (Vec)along) < 0.0f)
                speed = -speed;
            rope->speed = speed;

            Matrix m;
            func_00441F40(&m);
            if (func_00381900(rope, &m)) {
                u128 position = m.r[3];
                f32 zero = 0.0f;
                u128 flat = setY(position, zero);
                actor->position = flat;
                actor->positionTarget = flat;
                actor->positionStart = flat;
                actor->speedTarget = zero;
                actor->speed = zero;
                f32 height = func_0044C3A8(position);
                actor->height = height;
                actor->heightTarget = height;
                actor->heightStart = height;
                actor->riseTarget = zero;
                actor->riseSpeed = zero;
                actor->fall = zero;
                actor->fallEnd = zero;
                actor->fallStart = zero;
                actor->fallTarget = zero;
                actor->fallSpeed = zero;
                func_0033E304(actor);
            } else {
                release = true;
            }
        }
        if (!release)
            return;
        func_00381810(rope);
        actor->dropped = true;
        actor->delay = 0.15f;
    }
    actor->hanging = false;
}
}
