#include "game/entity/boss_bossBase.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vf __attribute__((vector_size(16)));
typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };
/* Layout inferred from the scale matrix, enable store and data lookup. */
struct Matrix { s128 row[4]; };
struct Ctrl { u8 pad[0x24]; Matrix *matrix; u8 gap[0x10]; bool enabled; };
struct Data { u8 pad[0x4C]; f32 value; };
/* matching device: vf0 supplies the homogeneous row of the scale matrix. */
register Vf unit asm("vf0");

extern "C" {
extern u8 D_006303E8[], D_006A3EC8[], boss_Weak_vtable[];
extern const char D_006BA858[], D_006BA938[], D_006BAC20[], D_006BADA0[];
extern const char D_006BADB0[], D_006BADC8[], D_006BADE0[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
void func_001043E8(void *, s32, s32);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
s32 func_00246F88(const char *, s32);
s32 func_0010B1AC();
void func_004432CC(void *);
void func_0010A7A4(void *);
void func_0010A9F8(void *, s32);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_0010EFE0(void *, const char *);
void func_00239624(void *);
void func_0010A7FC(void *, void *, const char *, void *, s32);
void func_00441F40(Matrix *);
Vf func_0044BD3C(f32, f32, f32, f32);
s32 func_001C1338();
Data *func_001C12D0(s32, s32);
void *func_0010F894(void *);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

extern "C" void boss_Weak_construct(u8 *self, const char *name, s32 first, s32 second)
{
    u8 *state = self + 0x16C;
    boss_bossBase_construct_base(self, Octaword_fromText(name), vec(0, 0, 0, 0), 6);
    AT(void *, 0) = boss_Weak_vtable;
    func_0010A7A4(self + 0x12C);
    AT(s32, 0x16C) = 0;
    AT(f32, 0x170) = 0.0f;
    AT(f32, 0x174) = 1.0f;
    AT(f32, 0x178) = 0.0f;
    AT(f32, 0x17C) = 0.0f;
    func_0010D3DC(self + 0x190);
    func_0010D3DC(self + 0x270);
    func_0010D530(self + 0x350);
    func_004432CC(self + 0x3D0);

    s32 index = func_00246F88(D_006BAC20, func_001C1338());
    AT(f32, 0x180) = func_001C12D0(index, func_0010B1AC())->value;
    func_0010D13C(self + 0x190, self, D_006BA858, 1, 1);
    func_0010D13C(self + 0x270, self, D_006BADA0, 2, 128);
    Ctrl &ctrl = AT(Ctrl, 0x270);
    AT(Ctrl, 0x270).enabled = true;
    Matrix scale, tmp;
    func_00441F40(&tmp);
    Vf diag = func_0044BD3C(2, 2, 2, 0);
    tmp.row[0] = (s128)__builtin_mips5900_vsub(14, diag, diag, diag);
    tmp.row[1] = (s128)__builtin_mips5900_vsub(13, diag, diag, diag);
    tmp.row[2] = (s128)__builtin_mips5900_vsub(11, diag, diag, diag);
    tmp.row[3] = (s128)unit;
    scale.row[0] = tmp.row[0];
    scale.row[1] = tmp.row[1];
    scale.row[2] = tmp.row[2];
    scale.row[3] = tmp.row[3];
    if (!AT(Ctrl, 0x270).matrix) {
        Matrix *m = (Matrix *)::operator new(sizeof(Matrix));
        func_00441F40(m);
        AT(Ctrl, 0x270).matrix = m;
    }
    *ctrl.matrix = scale;
    func_0010D6D4(self + 0x350, self, D_006BADB0, 0);

    AT(s32, 0x124) = first;
    AT(s32, 0x128) = second;
    u8 *child = (u8 *)::operator new(0x1F0);
    func_0010E4CC(child, self, Octaword_fromText(D_006BADC8), D_006303E8, 2);
    BASE->model = child;
    func_0010EFE0(child, D_006BA938);
    ((u8 *)BASE->model)[0x176] = 0;
    func_001043E8(self, 1, 1);
    func_0010A7FC(self + 0x12C, func_0010F894(((u8 *)BASE->model)), D_006BADE0, D_006A3EC8, 2);
    func_0010A9F8(self + 0x12C, 0);
    func_00239624(state);
}
