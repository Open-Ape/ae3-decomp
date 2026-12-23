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
typedef long long Pair __attribute__((vector_size(16)));

/* The curve's two matrices, two cached vectors and four words occupy 0xB0 bytes. */
struct Curve {
    s128 matrix[2][4];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
};
struct Data { u8 pad[0x30]; f32 f30, f34, f38, f3C, f40; };

static inline Vf withY(s128 pos, f32 y)
{
    Pair low;
    /* matching device: insert Y without disturbing X or the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    Pair high = __builtin_mips5900_pcpyud((Pair)pos, (Pair)pos);
    return (Vf)__builtin_mips5900_pcpyld(high, low);
}

static inline Vf add(Vf a, Vf b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: updating the vector in place keeps equal products apart. */
#define SCALE(v, factor) ({ f32 k_ = factor; v = __builtin_mips5900_vmulf(15, v, k_, v); })
#define MOVE(v, offset) v = __builtin_mips5900_vadd(15, v, offset, v)

extern "C" {
extern u8 boss_Missile_006A5320_vtable[];
extern const char D_006C1448[], D_006C1480[], D_006C1648[], D_006C1960[];
extern const char D_006C1968[], D_006C1980[], D_006C1998[], D_006C19A0[];
extern const char D_006C19B8[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
void func_001043E8(void *, s32, s32);
u8 *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0010CD14(void *);
void func_0010CEF4(void *, s32);
void func_00108EB0(void *);
s32 func_00246F88(const char *, s32);
s32 func_0010B1AC();
extern s64 D_006A2F28;
void func_00441F40(void *);
s32 func_001C3408();
Data *func_001C33A0(s32, s32);
/* matching device: the callee takes these as u128; passing vectors gives the same registers without extra moves. */
void func_0036F6DC(Curve *, Vf, Vf, Vf, Vf, s32);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void boss_Missile_006A5320_construct(u8 *self, s128 pos, s128 arg)
{
    Vec zero = vec(0, 0, 0, 0);
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C1960), zero, 6);
    Curve arc;
    AT(void *, 0) = boss_Missile_006A5320_vtable;
    AT(s64, 0x150) = nextSerial();
    func_00441F40(self + 0x170);
    func_00441F40(self + 0x1B0);
    func_0010D3DC(self + 0x260);
    func_0010D3DC(self + 0x340);
    func_0010D530(self + 0x420);
    func_00108EB0(self + 0x4A0);

    s32 index = func_00246F88(D_006C1448, func_001C3408());
    Data *data = func_001C33A0(index, func_0010B1AC());
    *(s128 *)&BASE->origin = pos;
    AT(f32, 0x240) = data->f40;
    AT(f32, 0x244) = data->f3C;
    AT(f32, 0x248) = data->f38;
    AT(f32, 0x24C) = data->f34;
    AT(f32, 0x250) = data->f30;
    func_0010D13C(self + 0x260, self, D_006C1968, 1, 1);
    func_0010CD14(self + 0x260);
    func_0010CEF4(self + 0x260, 1);
    func_0010D13C(self + 0x340, self, D_006C1980, 1, 1);
    func_0010D6D4(self + 0x420, self, D_006C1648, 0);
    func_001043E8(self, 2, 1);

    BASE->scenery = func_00103E60(self, D_006C1480, D_006C1998);
    AT(u8 *, 0x158) = func_00103E60(self, D_006C1480, D_006C19A0);
    AT(u8 *, 0x15C) = func_00103E60(self, D_006C1480, D_006C19B8);

    Vf dir = (Vf)arg;
    AT(u8 *, 0x158)[0x30] = 0;
    AT(u8 *, 0x15C)[0x30] = 0;
    /* Distances along the direction: 0, 80 and 20 units. */
    Vf a = dir;
    SCALE(a, 20.0f);
    SCALE(a, 0.0f);
    Vf ground = withY(pos, 0);
    Vf b = dir;
    SCALE(b, 20.0f);
    SCALE(b, 4.0f);
    Vf c = dir;
    SCALE(c, 20.0f);
    Vf high = withY(pos, 500);
    Vf last = add(high, a);
    Vf first = (Vf)pos;
    MOVE(first, (Vf)zero);
    Vf second = add(ground, c);
    Vf third = add(ground, b);
    func_00441F40(arc.matrix[0]);
    func_00441F40(arc.matrix[1]);
    func_0036F6DC(&arc, first, second, third, last, 0);
    AT(Curve, 0x170) = arc;
}
