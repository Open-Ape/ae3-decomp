#include "common.h"

/* matching device: -fno-optimize-sibling-calls keeps the last call apart from the return. */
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

struct Actor {
    void *table;
    u8 pad[0xD8];
    Bone *bone;
    u8 gapE0[16];
    s128 position, direction;
    u8 gap110[0x14];
    f32 radius, length;
    s32 model;
    const char *mark;
    void *owner;
    s64 serial;
    Part parts[5];
};

extern "C" {
extern s64 D_006A2F28;
extern u8 D_006A52D8[];
extern const char D_006C12B8[], D_006C1480[], D_006C19D0[], D_006C19E0[], D_006C19F0[];
extern const char D_006C1A00[], D_006C1A10[], D_006C1A20[];
Name func_0035AB88(const char *);
void func_00103AB0(void *, const Name &, s128, s32);
Bone *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_001043E8(void *, s32, u8);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void func_00485A80(Actor *p, s32 model, const char *mark, void *owner)
{
    /* The zero pair serves the three vectors below. */
    s128 zero = pair(0, 0);
    s128 origin = join(zero, zero);
    func_00103AB0(p, func_0035AB88(D_006C12B8), origin, 6);
    p->table = D_006A52D8;
    p->model = model;
    p->mark = mark;
    p->owner = owner;
    p->serial = nextSerial();
    func_0010D3DC(&p->parts[0]);
    func_0010D3DC(&p->parts[1]);
    func_0010D3DC(&p->parts[2]);
    func_0010D3DC(&p->parts[3]);
    func_0010D3DC(&p->parts[4]);
    p->bone = func_00103E60(p, D_006C1480, D_006C19D0);
    p->bone->enabled = 0;
    p->length = 1.0f;
    p->radius = 10.0f;
    p->position = join(zero, pair(300.0f, 0));
    p->direction = join(zero, pair(-1.0f, 0));
    func_0010D13C(&p->parts[0], p, D_006C19E0, 1, 0x61);
    func_0010D13C(&p->parts[1], p, D_006C19F0, 0, 0x70);
    func_0010D13C(&p->parts[2], p, D_006C1A00, 1, 0x61);
    func_0010D13C(&p->parts[3], p, D_006C1A10, 0, 0x70);
    func_0010D13C(&p->parts[4], p, D_006C1A20, 0, 0x70);
    func_001043E8(p, 1, 1);
}
