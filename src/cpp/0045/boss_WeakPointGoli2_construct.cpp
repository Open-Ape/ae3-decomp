#include "game/entity/boss_bossBase.h"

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
/* The fourth controller owns a matrix at +0x24 and an enable flag at +0x38. */
struct Matrix { s128 row[4]; };
struct Ctrl { u8 pad[0x24]; Matrix *matrix; u8 gap[0x10]; bool enabled; };

extern "C" {
extern u8 D_006A4280[], boss_WeakPointGoli2_vtable[];
extern const char D_006BB5C0[], D_006BB5D8[], D_006BB5F0[], D_006BB7D0[];
extern const char D_006BBBB0[], D_006BBBC0[], D_006BBBD8[], D_006BBBF0[];
extern const char D_006BBC00[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
u8 *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
void func_004432CC(void *);
void func_0010A7A4(void *);
void func_0010A9F8(void *, s32);
void func_00239624(void *);
void func_0010A7FC(void *, void *, const char *, void *, s32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_004585E0(Matrix *, s128);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

extern "C" void boss_WeakPointGoli2_construct(u8 *self, s32 first, s32 second)
{
    u8 *state = self + 0x134;
    boss_bossBase_construct_base(self, Octaword_fromText(D_006BBBB0), vec(0, 0, 0, 0), 6);
    AT(void *, 0) = boss_WeakPointGoli2_vtable;
    AT(s32, 0x134) = 0;
    AT(f32, 0x138) = 0.0f;
    AT(f32, 0x13C) = 1.0f;
    AT(f32, 0x140) = 0.0f;
    AT(f32, 0x144) = 0.0f;
    func_0010A7A4(self + 0x148);
    func_0010D3DC(self + 0x190);
    func_0010D3DC(self + 0x270);
    func_0010D3DC(self + 0x350);
    func_0010D3DC(self + 0x430);
    func_0010D530(self + 0x510);
    func_0010D530(self + 0x590);
    func_004432CC(self + 0x610);

    AT(s32, 0x12C) = first;
    AT(s32, 0x124) = second;
    AT(f32, 0x128) = 0.0f;
    BASE->scenery = func_00103E60(self, D_006BB7D0, D_006BBBC0);
    AT(f32, 0x130) = 0.0f;
    func_00239624(state);
    func_0010A7FC(self + 0x148, BASE->scenery, D_006BBBD8, D_006A4280, 2);
    func_0010A9F8(self + 0x148, 0);
    func_0010D13C(self + 0x190, self, D_006BB5C0, 4, 8);
    func_0010D13C(self + 0x270, self, D_006BB5D8, 4, 8);
    func_0010D13C(self + 0x350, self, D_006BB5F0, 4, 8);
    func_0010D13C(self + 0x430, self, D_006BBBF0, 0, 128);

    Ctrl &ctrl = AT(Ctrl, 0x430);
    AT(Ctrl, 0x430).enabled = true;
    Matrix scale, tmp;
    func_00441F40(&tmp);
    scale = *func_004585E0(&tmp, func_0044BD3C(2, 2, 2, 0));
    if (!AT(Ctrl, 0x430).matrix) {
        Matrix *m = (Matrix *)::operator new(sizeof(Matrix));
        func_00441F40(m);
        AT(Ctrl, 0x430).matrix = m;
    }
    *ctrl.matrix = scale;
    func_0010D6D4(self + 0x510, self, D_006BBC00, 0);
    func_0010D6D4(self + 0x590, self, D_006BBC00, 0);
}
