/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 getY(u128 v)
{
    Words lane = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(lane));
    return y;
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

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    u128 facing;
};

struct Hit {
    u128 point, direction;
    s32 unk20;
    f32 power;
};

struct Reaction {
    u8 pad0[0x14];
    Actor *actor;
    s32 kind;
};

struct Stagger {
    const void *table;
    u8 pad4[0x68];
    Actor *actor;
    s32 kind, step, unk78, unk7C, unk80, unk84, unk88;
    u8 pad8C[0x14];
};

struct KindList {
    s32 kinds[3];
};

extern "C" {
extern const u8 CatchTarget_Monkey_vtable[];
extern u8 gameRandom[];
extern const KindList D_00712A28;
void *_Znwj(u32);
s32 net_getSide(Actor *, u128);
f32 Random_nextFloat(void *);
void AimTarget_construct_base(Stagger *, s32, s32, f32);

/* Picks how the actor staggers from where and how it was hit, and starts that action. */
Stagger *CatchList_createTarget(Reaction *self, s32 first, s32 second, Hit *hit)
{
    s32 kind = self->kind;

    if (kind != 18) {
        Actor *actor = self->actor;
        u128 flat = setY(hit->direction, 0.0f);
        u128 position = setY(actor->position, actor->height);
        u128 facing = actor->facing;
        Vec dir = normalize((Vec)flat);
        u128 push = (u128)dir;
        if (kind == 13) {
            KindList list = D_00712A28;
            kind = list.kinds[net_getSide(actor, push)];
        } else if (kind != 12 && (u32)(kind - 16) >= 2 && kind != 19) {
            s32 strong = 0;
            Vec offset = sub((Vec)hit->point, (Vec)position);
            if (getY((u128)offset) >= 5.0f || Random_nextFloat(gameRandom) > 0.8f)
                strong = 1;
            f32 along = dot((Vec)push, (Vec)facing);
            if (along >= 0.707107f) {
                kind = strong ? 3 : 2;
            } else {
                Vec side = cross((Vec)push, (Vec)facing);
                bool left = getY((u128)side) < 0.0f;
                kind = left ? 8 : 10;
                kind += strong;
                if (along < 0.0f)
                    kind -= 4;
            }
        }
    }

    f32 power = hit->power;
    Stagger *action = (Stagger *)_Znwj(sizeof(Stagger));
    Actor *actor = self->actor;
    AimTarget_construct_base(action, first, second, power);
    action->step = -1;
    action->actor = actor;
    action->table = CatchTarget_Monkey_vtable;
    action->unk78 = 0;
    action->unk7C = 0;
    action->unk80 = 0;
    action->unk84 = 0;
    action->kind = kind;
    action->unk88 = 2;
    return action;
}
}
