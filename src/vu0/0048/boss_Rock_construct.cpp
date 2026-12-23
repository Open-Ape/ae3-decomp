#include "game/entity/boss_bossBase.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vf __attribute__((vector_size(16)));
typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of float words before combining the four lanes. */
static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };
typedef long long Pair __attribute__((vector_size(16)));
/* Fields inferred from the motion solver, random ranges and translation matrix. */
struct Motion { f32 y, end, duration, start, height, speed; };
struct Data {
    u8 pad[0x74];
    f32 height, top, bottom, stepX, stepZ, baseZ, maxTime, minTime;
};
struct Matrix { u128 x, y, z, w; };
struct Ctrl { u8 pad[0x24]; Matrix *matrix; u8 gap[0x10]; bool enabled; };
/* matching device: vf0 holds the homogeneous unit vector. */
register Vf unit asm("vf0");

extern "C" {
extern u8 boss_Rock_vtable[];
extern const char D_006C1B08[], D_006C24D0[], D_006C27B8[], D_006C27C0[];
extern const char D_006C2C90[], D_006C2C98[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
u8 *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0010D0BC(void *, s128);
void func_0010CD14(void *);
void func_00105E98(Motion *, s32);
extern Data *D_00631638;
extern u8 D_00631690, D_00698E48;
void func_00441F40(Matrix *);
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(void *, f32, f32);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

extern "C" void boss_Rock_construct(u8 *self, s32 column, s32 row)
{
    s32 side = 0;
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C2C90), vec(0, 0, 0, 0), 6);
    AT(void *, 0) = boss_Rock_vtable;
    func_0010D530(self + 0x150);
    func_0010D530(self + 0x1D0);
    func_0010D3DC(self + 0x250);
    D_00631690 = 0;
    BASE->scenery = func_00103E60(self, D_006C24D0, D_006C2C98);
    f32 x = (column - 1) * D_00631638->stepX;
    f32 z = row * D_00631638->stepZ + D_00631638->baseZ;
    AT(f32, 0x140) = 0;
    AT(f32, 0x144) = 0;
    f32 dx = func_0036F548(&D_00698E48, 0, 0);
    f32 dz = func_0036F548(&D_00698E48, 0, 0);
    switch (column) {
    case 0: break;
    case 1: side = func_0036F508(&D_00698E48, 0, 2); break;
    case 2: side = 1; break;
    }

    f32 time = func_0036F548(&D_00698E48, D_00631638->minTime, D_00631638->maxTime);
    f32 start = func_0036F548(&D_00698E48, D_00631638->bottom, D_00631638->top);
    Motion motion;
    motion.y = 0;
    motion.height = 0;
    motion.speed = 0;
    motion.start = start;
    motion.duration = time;
    motion.end = 0;
    motion.height = D_00631638->height;
    func_00105E98(&motion, 0);
    s32 active = 1;
    *(u8 *)&BASE->f79 = active;
    AT(f32, 0x148) = 1;
    switch (side) {
    case 0: {
        s128 velocity = vec(-dx / time, motion.speed, -dz / time, 0);
        s128 position = vec(x + dx, motion.y, z + dz, 0);
        *(s128 *)&BASE->origin = position;
        AT(s128, 0x130) = velocity;
        break;
    }
    case 1: {
        s128 velocity = vec(dx / time, motion.speed, dz / time, 0);
        s128 position = vec(x - dx, motion.y, z - dz, 0);
        *(s128 *)&BASE->origin = position;
        AT(s128, 0x130) = velocity;
        break;
    }
    }

    func_0010D13C(self + 0x250, self, D_006C1B08, 1, 33);
    func_0010D0BC(self + 0x250, vec(0, 0, 1, 0));
    Ctrl &ctrl = AT(Ctrl, 0x250);
    AT(Ctrl, 0x250).enabled = true;
    s128 offset = vec(0, 10, -10, 0);
    Matrix translation, tmp;
    /* matching device: reserve vf1 for the merge. Its incoming contents are immaterial
       because the two masks replace all four lanes before the row is stored. */
    register Vf w asm("vf1");
    asm("" : "=j"(w));
    func_00441F40(&tmp);
    w = __builtin_mips5900_vmove(7, (Vf)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(u128)0;
    Pair axis = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Vec)unit));
    Pair yAxis = __builtin_mips5900_pcpyud(axis, zero);
    Vec xAxis = __builtin_mips5900_prot3w((Vec)yAxis);
    Vec zAxis = __builtin_mips5900_prot3w(xAxis);
    tmp.y = (u128)yAxis;
    tmp.w = (u128)w;
    tmp.x = (u128)xAxis;
    tmp.z = (u128)zAxis;
    translation.x = tmp.x;
    translation.y = tmp.y;
    translation.z = tmp.z;
    translation.w = tmp.w;
    if (!AT(Ctrl, 0x250).matrix) {
        Matrix *m = (Matrix *)::operator new(sizeof(Matrix));
        func_00441F40(m);
        AT(Ctrl, 0x250).matrix = m;
    }
    *ctrl.matrix = translation;
    func_0010D6D4(self + 0x150, self, D_006C27B8, 0);
    func_0010D6D4(self + 0x1D0, self, D_006C27C0, 0);
    func_0010CD14(self + 0x150);
    AT(f32, 0x334) = 0;
}
