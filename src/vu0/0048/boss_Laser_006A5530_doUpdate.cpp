#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: use the VU0 constant W lane as the numerator. */
register Vec unit asm("vf0");

/* matching device: pack each pair of scalar words before combining the halves. The const parameters place the
   constants straight into the packs. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 add(s128 a, s128 b)
{
    Vec r = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
    return (s128)r;
}

static inline s128 normalize(s128 v)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, (Vec)v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return (s128)d;
}

/* matching device: word fields keep the name copies independent of the 128-bit position load. */
struct Name { s32 word[8]; } __attribute__((aligned(16)));
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165494. */
struct Handle {
    s16 index, generation;
    Handle(const Handle &h) : index(h.index), generation(h.generation) {}
};

/* Inferred from the state and timer tests common to these handlers. */
struct boss_Laser_006A5530 {
    u8 pad[0x60];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    bool blocked;
    u8 gap79[0x77];
    s128 position;
    u8 gap100[0x24];
    Handle effect;
};

extern "C" {
extern s32 D_0072C784;
extern const char D_006C2CD0[], D_006C2CE8[];
Name Octaword_fromText(const char *);
Handle func_00165494(const Name &, s128, s128, s128);
void func_00104470(boss_Laser_006A5530 *, s32);
/* matching device: the name, text and owner are pointers here; the definition takes them as words. */
void BulletEntity_006AEAB8_create(const Name &, const char *, s128, s128, void *);
}

/* matching device: the explicit copy keeps the returned name and its copy in separate stack slots. */
static inline Name effectName(const char *text)
{
    Name name = Octaword_fromText(text);
    return Name(name);
}

extern "C" void boss_Laser_006A5530_doUpdate(boss_Laser_006A5530 *p)
{
    s32 step = -1;
    if (!p->blocked && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        p->effect = func_00165494(effectName(D_006C2CD0), add(p->position, vec4(0.0f, 50.0f, 80.0f, 0.0f)),
                                  vec4(9.0f, 9.0f, 9.0f, 0.0f), normalize(vec4(0.0f, -1.0f, 1.0f, 0.0f)));
        func_00104470(p, 1);
        p->timer = 0.15f;
        break;
    case 1:
        if (++D_0072C784 == 5) {
            BulletEntity_006AEAB8_create(Octaword_fromText(D_006C2CE8), D_006C2CE8, add(p->position, vec4(0.0f, -7.0f, 5.0f, 0.0f)),
                          vec4(0.0f, 0.0f, 1.0f, 0.0f), p);
            D_0072C784 = 0;
        }
        break;
    case 2:
        break;
    }
}
