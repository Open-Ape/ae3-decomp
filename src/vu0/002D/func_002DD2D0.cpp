/* func_002DD2D0: the bomb state of the player's gadget handler (func_002DD158 enters it). On entry it builds a frame
 * from the facing direction, 4 units ahead at the actor's height plus 2, and drops the bomb there when the place is
 * free; the gauge is lowered and the gadget put away when it is used up. The state ends after its duration. */
#include "common.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name {
    s128 q[2];
    /* matching device: copy both quadwords into the by-value argument. */
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* The rows are 128-bit integers: vector-typed rows would conflict with the float loads. */
struct Matrix {
    s128 side, up, forward, position;
};

/* Slot and state field names are inferred from the tests and offsets below. */
struct Slot {
    s16 amount, limit, pad;
    bool ready() const
    {
        if (limit > 0) {
            if (amount <= 0)
                return false;
        }
        return true;
    }
};

struct Self {
    u8 pad0[0x1D0];
    Slot slots[4];
    u8 pad1E8[0x28];
    s128 position;
    s128 forward;
    u8 pad230[0x4C4];
    s32 flags;
    u8 pad6F8[0x10];
    s32 selected;
    u8 pad70C[0x10];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
    u8 pad730[8];
    f32 height;
    u8 pad73C[4];
    void (*next)(Self *);
#ifdef VERSION_SCPS_15096
    u8 pad744[0x10];
#else
    u8 pad744[0x18];
#endif
    s32 child;
    u8 pad760[4];
    s32 f764;
};

extern "C" {
extern f32 D_00635488;
extern const char D_006FE3E0[];
extern Name D_006FE3A0, D_006FE3C0;
void func_00441F40(Matrix *);
s32 func_002E9BD4(Vec *);
s128 *func_00221680(void);
/* matching device: the pointers are typed; the definition takes four words. */
s32 func_002BFD48(s128 *, const char *, s32, Matrix *);
/* matching device: the name is passed by value; the definitions take its address as a word. */
s32 func_002767B8(Self *, Name, s32);
s32 func_00268D10(s32, Name, s32);
s32 func_002E1E20(Self *);
void func_002DD880(Self *);
void func_002DD2D0(Self *self);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline Vec withY(s128 v, f32 y)
{
    Words xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((Words)v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

void func_002DD2D0(Self *self)
{
    if (self->timer == 0) {
        self->timer = D_00635488 * 15.5f;
        Matrix frame;
        func_00441F40(&frame);
        s128 forward = self->forward;
        Vec up = unitY();
        Vec side = cross(up, (Vec)forward);
        frame.side = raw(side);
        frame.up = raw(up);
        frame.forward = forward;
        frame.position = raw(add(withY(self->position, self->height + 2.0f), scale((Vec)forward, 4.0f)));
        if (func_002E9BD4((Vec *)&frame.position)) {
            if (func_002BFD48(func_00221680(), D_006FE3E0, self->f764, &frame)) {
                if (self->slots[3].limit >= 0) {
                    if (--self->slots[3].amount < 0)
                        self->slots[3].amount = 0;
                }
            }
            if (!self->slots[self->selected].ready()) {
                func_002767B8(self, D_006FE3A0, 0);
                func_00268D10(self->child, D_006FE3C0, 0);
            }
        }
    }
    if (self->flags & 0x800000)
        self->flags |= 0x1008;
    if (func_002E1E20(self))
        return;
    self->timer += D_00635488;
    self->flags |= 0x20;
    if (self->duration <= self->timer) {
        self->timer = 0;
        self->flags |= 0x10;
        self->next = func_002DD880;
    }
}
