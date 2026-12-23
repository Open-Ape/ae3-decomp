#include "common.h"
#include <stddef.h>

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
typedef struct {
    void *vt;
    u8 pad4[0x94];
    s32 count;
    void *items[16];
    void *fDC;
    u8 padE0[0x10];
    v4si pos, dir;
    u8 pad110[0x14];
    u8 f124;
    u8 pad125[3];
    s32 f128;
    u8 pad12C[4];
    u8 ctrl[0xE0], b[0x80], c[0x80], d[0x80];
} Obj;
typedef struct { u8 pad[0x9C]; s32 f9C; } Data;

void func_0010D530(void *);
void func_00443490(void *);
void func_0010D6D4(void *, Obj *, const char *, s32);
s32 func_0010B1AC(void);
s32 func_001C2AD0(void);
s32 func_00246F88(const char *, s32);
Data *func_001C2A68(s32, s32);
void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
void *func_00103E60(Obj *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, const char *, s32, s32);
extern u8 boss_ThrowObject_006A5110_vtable[];
extern const char D_006BF988[];
extern const char D_006C0298[];
extern const char D_006C03D0[];
extern const char D_006C0558[];
extern const char D_006C0568[];
extern const char D_006C0CD0[];
extern const char D_006C0CE0[];
extern const char D_006C0CF0[];

void boss_ThrowObject_006A5110_construct(Obj *p)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006C0CD0);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_ThrowObject_006A5110_vtable;
    func_0010D3DC(p->ctrl);
    func_0010D530(p->b);
    func_0010D530(p->c);
    func_00443490(p->d);
    p->f128 = func_001C2A68(func_00246F88(D_006C03D0, func_001C2AD0()), 0)->f9C;
    s32 n = p->count;
    p->count = n + 1;
    /* matching device: add the scaled index before the offset of the item array. */
    *(void **)((u8 *)p + (n << 2) + offsetof(Obj, items)) = p->d;
    func_0010D13C(p->ctrl, p, D_006BF988, 0, 1);
    func_0010D6D4(p->b, p, D_006C0558, 0);
    func_0010D6D4(p->c, p, D_006C0568, 0);
    if (!func_0010B1AC())
        p->fDC = func_00103E60(p, D_006C0298, D_006C0CE0);
    else
        p->fDC = func_00103E60(p, D_006C0298, D_006C0CF0);
    p->pos = MakeVec4(0.0f, 0.0f, -300.0f, 0.0f);
    func_001043E8(p, 1, 1);
    p->f124 = 0;
    p->dir = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
}
