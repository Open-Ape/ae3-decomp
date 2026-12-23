#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { s128 a, b; } Name;

/* Layout inferred from the constructor calls and the stores to the object. */
typedef struct Obj {
    void *vt;
    u8 pad4[0xEC];
    s128 pos, dir;
    u8 pad110[0x20];
    s128 copy;
    f32 f140, f144;
    s32 f148, f14C;
    s64 serial;
    u8 f158;
    u8 pad159[7];
    u8 a[0xE0], b[0xE0], c[0xE0];
} Obj;

void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, const char *, s32, s32);
extern s64 D_006A2F28;

static inline s64 NextSerial(void)
{
    return D_006A2F28++;
}

extern u8 boss_FireWave_vtable[];
extern const char D_006BEC38[];
extern const char D_006BF748[];
extern const char D_006BF758[];
extern const char D_006BF768[];

void boss_FireWave_construct(Obj *p, s128 pos, s128 dir)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006BF748);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_FireWave_vtable;
    p->serial = NextSerial();
    func_0010D3DC(p->a);
    func_0010D3DC(p->b);
    func_0010D3DC(p->c);
    func_0010D13C(p->a, p, D_006BF758, 0, 16);
    func_0010D13C(p->b, p, D_006BEC38, 0, 16);
    func_0010D13C(p->c, p, D_006BF768, 0, 16);
    p->f158 = 0;
    p->copy = pos;
    p->f140 = 60.0f;
    p->f144 = 40.0f;
    p->pos = pos;
    p->dir = dir;
    p->f148 = 0;
    p->f14C = 3;
}
