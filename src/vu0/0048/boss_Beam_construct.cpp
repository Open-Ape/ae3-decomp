#include "game/entity/boss_bossBase.h"

typedef int Words __attribute__((vector_size(16)));

static inline s128 pair(f32 a, f32 b)
{
    s128 r;
    /* matching device: pair two scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a));
    return r;
}

static inline s128 join(s128 xy, s128 zw) { return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy); }

struct Name { s128 lo, hi; };
struct Part { u8 pad[0xE0]; };
struct Bone { u8 pad[0x30]; u8 enabled; };

struct boss_Beam : boss_bossBase {
    f32 radius, length;
    s32 target;
    const char *mark;
    void *owner;
    s64 serial;
    Part effects[5];

    boss_Beam();
};

extern "C" {
extern s64 D_006A2F28;
extern u8 boss_Beam_vtable[];
extern const char D_006C12B8[], D_006C1480[], D_006C19D0[], D_006C19E0[], D_006C19F0[];
extern const char D_006C1A00[], D_006C1A10[], D_006C1A20[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
Bone *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_001043E8(void *, s32, u8);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void boss_Beam_construct(boss_Beam *p, s32 model, const char *mark, void *owner)
{
    /* The zero pair serves the three vectors below. */
    s128 zero = pair(0, 0);
    s128 origin = join(zero, zero);
    boss_bossBase_construct_base(p, Octaword_fromText(D_006C12B8), origin, 6);
    *(void **)p = boss_Beam_vtable;
    p->target = model;
    p->mark = mark;
    p->owner = owner;
    p->serial = nextSerial();
    func_0010D3DC(&p->effects[0]);
    func_0010D3DC(&p->effects[1]);
    func_0010D3DC(&p->effects[2]);
    func_0010D3DC(&p->effects[3]);
    func_0010D3DC(&p->effects[4]);
    p->scenery = func_00103E60(p, D_006C1480, D_006C19D0);
    ((Bone *)p->scenery)->enabled = 0;
    p->length = 1.0f;
    p->radius = 10.0f;
    *(s128 *)&p->origin = join(zero, pair(300.0f, 0));
    *(s128 *)&p->direction = join(zero, pair(-1.0f, 0));
    func_0010D13C(&p->effects[0], p, D_006C19E0, 1, 0x61);
    func_0010D13C(&p->effects[1], p, D_006C19F0, 0, 0x70);
    func_0010D13C(&p->effects[2], p, D_006C1A00, 1, 0x61);
    func_0010D13C(&p->effects[3], p, D_006C1A10, 0, 0x70);
    func_0010D13C(&p->effects[4], p, D_006C1A20, 0, 0x70);
    func_001043E8(p, 1, 1);
}
