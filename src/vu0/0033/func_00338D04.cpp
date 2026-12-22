// Finds the ground under the remote control car: lands on it, sinks in water, follows moving ground, or falls.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

struct Track {
    f32 time, duration;
    u8 pad08[8];
    Vec value, target, start;
    f32 yTime, yDuration;
    u8 pad48[4];
    f32 y, targetY, startY;
};
struct Matrix { u128 r[4]; };
struct Ground {
    struct Table {
        void *slots[3];
        s32 (*matrix)(Ground *, u128, Matrix *);
    } *table;
};
struct Hit {
    u128 point, normal;
    Ground *ground;
    s32 field24, index;
    u8 hit;
};

/* matching device: packed equality reduction. */
static inline s32 equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const { return equal(a, rhs.a) && equal(b, rhs.b); }
};
/* The position and velocity tracks are inferred from their uses. */
struct Car {
    u8 pad[0xD0];
    Track position;
    u8 pad130[0x2C0 - 0x130];
    Track velocity;
    u8 pad320[0x90];
    u128 normal;
    u8 pad3C0[0x3B];
    u8 airborne;
    u8 pad3FC[4];
    void *surface;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_0070F380;
extern const u128 D_0070F3A0;
void func_003474EC(s32, Vec, u128, u8);
void func_002903B8(Hit *, Vec, u128, s32, s32, u8, f32);
Name *func_002907FC(s32);
void func_00338A04(Car *, s32);
void func_00441F40(Matrix *);
void func_003560F4(Track *, const Matrix *);
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((Words)v)); }

static inline f32 clamp(f32 v, f32 low, f32 high)
{
    /* matching device: the EE max and min instructions, one after the other in the same register. */
    asm("max.s %0,%0,%1" : "+f"(v) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}

static inline f32 limit(f32 v, f32 most) { return clamp(v, -most, most); }

static inline Vec row(u128 a) { return (Vec)a; }
/* The unused result argument of the add decides which operand register is reused. */
static inline Vec addOntoFirst(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec addOntoSecond(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, b); }

extern "C" void func_00338D04(Car *self, u128 *step)
{
    Track *place = &self->position;
    u128 here = setY((u128)self->position.value, self->position.y);
    f32 reach = 3.0f;
    f32 fall = self->velocity.y * D_00635488;
    if (fall <= -reach)
        reach = -fall;
    u8 kind = 0;
    s32 owner = 5;
    Vec pos = row(here);
    /* matching device: keep the order of the two constant arguments. */
    asm("" : "+r"(kind), "+r"(owner));
    u128 up = setY(0, reach);
    u128 low = setY(0, 0.5f);
    Vec lowOffset = row(low);
    /* matching device: finish the lower offset before the upper one, in separate registers. */
    asm("" : "+j"(lowOffset), "+r"(up) : "r"(low));
    Vec lower = addOntoSecond(pos, lowOffset);
    u128 bottom = (u128)lower;
    /* matching device: compute the lower point before the upper one. */
    asm("" : "+j"(pos) : "r"(bottom));
    Vec top = addOntoFirst(pos, row(up));
    func_003474EC(owner, top, bottom, kind);
    Hit hit;
    func_002903B8(&hit, top, bottom, 0, 0, 0, 1.0f);
    if (hit.hit) {
        self->airborne = 0;
        Name *surface = func_002907FC(hit.index);
        Name water = D_0070F380;
        if (*surface == water) {
            func_00338A04(self, 1);
        } else if (self->velocity.y <= 0.0f) {
            self->surface = func_002907FC(hit.index);
            if (getY((u128)hit.normal) > 0.5f) {
                self->position.targetY = self->position.startY = self->position.y = getY((u128)hit.point);
                self->normal = (u128)hit.normal;
                self->position.yTime = self->position.yDuration = 0.0f;
            }
            *step = setY(*step, 0.0f);
            self->velocity.targetY = self->velocity.startY = self->velocity.y = 0.0f;
            self->velocity.yTime = self->velocity.yDuration = 0.0f;
            if (hit.ground) {
                Matrix matrix;
                func_00441F40(&matrix);
                if (hit.ground->table->matrix(hit.ground, D_0070F3A0, &matrix) & 0xFF)
                    func_003560F4(place, &matrix);
            }
        }
    } else {
        self->velocity.yDuration = 0.0f;
        self->velocity.yTime = 0.0f;
        self->surface = 0;
        self->airborne = 1;
        f32 y = limit(self->velocity.y + -12.0f, 1200.0f);
        self->velocity.targetY = self->velocity.startY = self->velocity.y = y;
    }
}
