/* matching device: -mvu0-use-vf1-vf31 enables the offset position.
   -fno-optimize-sibling-calls keeps the last state change on the common exit. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { char chars[32]; };

extern "C" void func_00441F40(void *);
struct Matrix {
    s128 rows[4];
    Matrix() { func_00441F40(this); }
};

/* Layout inferred from the state dispatch, the three doubles and the orbit. */
struct Actor {
    u8 pad00[0x58];
    s32 state;
    u8 pad5C[4];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 disabled;
    u8 pad79[2];
    u8 active;
    u8 pad7C[0x64];
    void *model;
    u8 padE4[0xC];
    s128 position, direction;
    u8 pad110[0x18];
    s32 count;
    u8 pad12C[4];
    void *shadow;
    u8 pad134[0x22C];
    u8 effect[0x1CC8];
    f32 health, maxHealth;
    u8 pad2030[0xD80];
    Vec center;
    f32 orbit;
    u8 pad2DC4[0xC];
    s128 offset;

    s32 activeStep() const
    {
        s32 value = -1;
        if (!disabled && !(timer > 0.0f))
            value = step;
        return value;
    }
};

extern "C" {
extern f32 D_00635488;
extern const char D_006C08D0[], D_006BF9E0[];
int sprintf(char *, const char *, ...);
void func_0035AB88(Name *, const char *);
Actor *func_0020B130(const Name *);
void func_001043E8(Actor *, s32, s32);
void func_00104470(Actor *, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00468E24(const Matrix *, s128);
s128 func_0047DACC(s128, f32);
bool func_0047EB4C();
s32 func_0047EA84();
Actor *func_0047EB04(s32);
void func_0047EA1C(Actor *);
void func_0027651C(void *, s32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
}

/* The key and the formatted text share one 32-byte type, so both can reuse either stack slot. */
static inline Actor *findDouble(s32 index)
{
    Name name, text;
    sprintf(text.chars, D_006C08D0, index);
    func_0035AB88(&name, text.chars);
    return func_0020B130(&name);
}

static inline void startDouble(s32 index, f32 delay, s32 count)
{
    Actor *a = findDouble(index);
    if (a) {
        func_001043E8(a, 1, 1);
        a->count = count;
        a->timer = delay;
    }
}

static inline Matrix &setRotationY(Matrix &m, f32 angle)
{
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = func_0044BD3C(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0] = x;
    m.rows[1] = y;
    m.rows[2] = z;
    m.rows[3] = w;
    return m;
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    return setRotationY(m, angle);
}

static inline s128 doublePosition(s32 index)
{
    Actor *a = findDouble(index);
    return !a ? func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f) : a->position;
}

static inline s128 doubleDirection(s32 index)
{
    Actor *a = findDouble(index);
    return !a ? func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f) : a->direction;
}

extern "C" void func_0047B0E0(Actor *p)
{
    switch (p->activeStep()) {
    case 0: {
        f32 ratio = p->health / p->maxHealth;
        if (ratio >= 0.66f) {
            startDouble(0, 0.0f, 1);
            startDouble(1, 0.0f, 1);
            startDouble(2, 0.0f, 1);
        } else if (ratio >= 0.33f) {
            startDouble(0, 0.0f, 1);
            startDouble(1, 0.5f, 1);
            startDouble(2, 1.0f, 1);
        } else {
            startDouble(0, 0.0f, 3);
            startDouble(1, 0.0f, 3);
            startDouble(2, 0.0f, 3);
        }
        func_00104470(p, 1);
        p->timer = 0.02f;
        break;
    }
    case 1:
        p->active = 1;
        break;
    }

    p->orbit += D_00635488;
    p->position = Pack(0.0f, 10000.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < 3; i++) {
        Matrix m = rotationY(i * 2.0943949f + p->orbit * 0.2f);
        Vec offset = (Vec)func_00468E24(&m, p->offset);
        Vec center = p->center;
        offset = __builtin_mips5900_vmulf(15, offset, 2.0f, offset);
        s128 position = func_0047DACC((s128)__builtin_mips5900_vadd(15, center, offset, center), 10.0f);
        Actor *a = findDouble(i);
        if (a)
            a->position = position;
    }
    if (func_0047EB4C()) {
        s32 index = func_0047EA84();
        s128 *position = &p->position;
        *position = doublePosition(index);
        s128 *direction = &p->direction;
        *direction = doubleDirection(index);
        func_0027651C(p->model, 1);
        func_0027651C(p->shadow, 1);
        func_0010CD14(p->effect);
        func_0010EFE0(p->model, D_006BF9E0);
        func_0010EFE0(p->shadow, D_006BF9E0);
        func_0010EFE0(p->model, D_006BF9E0);
        func_0010EFE0(p->shadow, D_006BF9E0);
        for (s32 i = 0; i < 3; i++) {
            Actor *a = func_0047EB04(i);
            if (a)
                func_0047EA1C(a);
        }
        func_001043E8(p, 12, 1);
    }
}
