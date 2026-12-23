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
typedef struct Obj Obj;
typedef struct { u8 pad[0x2C]; void (*matrix)(s128 *, Obj *); } Vtable;
typedef struct { void *vt; f32 a, b, c, d; } Part;
struct Obj {
    Vtable *vt;
    u8 pad4[0x94];
    s32 count;
    Part *items[16];
    void *fDC;
    u8 padE0[0x50];
    u8 ctrl[0xE0];
    Part part;
};

void func_0010D080(void *, s128);
void func_0010CD14(void *);
void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
void *func_00103E60(Obj *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, const char *, s32, s32);
extern u8 D_006A3390[];
extern u8 boss_ShildSp_vtable[];
extern const char D_006BF7F0[];
extern const char D_006C0298[];
extern const char D_006C0830[];
extern const char D_006C0DC8[];

void boss_ShildSp_construct(Obj *p)
{
    Part *part = &p->part;
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006C0830);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = (Vtable *)boss_ShildSp_vtable;
    func_0010D3DC(p->ctrl);
    p->part.vt = D_006A3390;
    p->part.a = 0.0f;
    p->part.b = 0.0f;
    p->part.c = 0.0f;
    p->part.d = 0.0f;
    p->fDC = func_00103E60(p, D_006C0298, D_006C0DC8);
    s32 n = p->count;
    p->count = n + 1;
    /* matching device: add the scaled index before the offset of the item array. */
    *(Part **)((u8 *)p + (n << 2) + offsetof(Obj, items)) = part;
    func_0010D13C(p->ctrl, p, D_006BF7F0, 2, 128);
    s128 matrix[4];
    p->vt->matrix(matrix, p);
    func_0010D080(p->ctrl, matrix[3]);
    func_0010CD14(p->ctrl);
    p->part.a = 0.0f;
    p->part.b = 0.0f;
    func_001043E8(p, 1, 1);
}
