/* matching device: -mvu0-use-vf1-vf31 enables the matrix rows on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Name { s128 q[2]; };
struct Node { void *(**vtable)(Node *, u128); };

extern "C" {
extern const char D_006B9D28[], D_006B9D38[], D_006B9D48[];
extern u128 D_006B9D10;
extern u8 D_00698E48[];
f32 func_001044B8(void *, s32);
void func_0010CD14(void *);
Node *entities_find_0020B130(Name *);
Name Octaword_fromText(const char *);
u128 func_00359D08();
s32 func_0036F508(void *, s32, s32);
void func_0037D93C(void *, const char *);
void func_00441F40(Matrix *);
void func_0044E160(void *);
void *_Znwj(u32);
}

struct Effect {
    u8 pad[0x24];
    Matrix *place;
    u8 gap28[0xB8];
};

/* Inferred from the two countdown pairs and the effect array. */
struct boss_Antenna {
    u8 pad[0x128];
    s32 burstLimit, burstCount, sparkLimit, sparkCount;
    u8 gap138[0xEE8];
    Effect bursts[7];
    u8 gap1640[0xA0];
    Effect spark;
};

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = (u128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline u128 Scale(u128 v, f32 f)
{
    v4sf r;
    return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, r);
}
static inline s32 Random(s32 low, s32 high) { return func_0036F508(D_00698E48, low, high); }

static inline void Refresh(const char *text)
{
    Name name = Octaword_fromText(text);
    Node *node = entities_find_0020B130(&name);
    if (node)
        func_0037D93C(node->vtable[2](node, D_006B9D10), D_006B9D38);
}

/* Refresh two named objects, then restart a random burst effect and the spark effect when their counters pass
   the limits. New limits are shorter while func_001044B8 is below 2.5. */
extern "C" void boss_Antenna_doUpdate(boss_Antenna *p)
{
    func_0044E160(p);
    Refresh(D_006B9D28);
    Refresh(D_006B9D48);
    if (++p->burstCount > p->burstLimit) {
        s32 index = Random(0, 5);
        u128 offset = Scale(func_00359D08(), 40.0f);
        Effect *burst = &p->bursts[index];
        Matrix place = Translate(offset);
        if (!p->bursts[index].place) {
            Matrix *fresh = (Matrix *)_Znwj(sizeof(Matrix));
            func_00441F40(fresh);
            p->bursts[index].place = fresh;
        }
        *burst->place = place;
        func_0010CD14(burst);
        p->burstCount = 0;
        if (func_001044B8(p, 0) < 2.5f)
            p->burstLimit = Random(0, 2) + 1;
        else
            p->burstLimit = Random(0, 16) + 8;
    }
    if (++p->sparkCount > p->sparkLimit) {
        func_0010CD14(&p->spark);
        p->sparkCount = 0;
        if (func_001044B8(p, 0) < 2.5f)
            p->sparkLimit = Random(10, 20);
        else
            p->sparkLimit = Random(20, 40);
    }
}
