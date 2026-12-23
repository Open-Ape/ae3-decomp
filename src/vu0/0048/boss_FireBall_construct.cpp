#include "common.h"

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
/* Inferred from the scalar motion update and the two lane selections. */
struct Motion { f32 y, end, duration, start, height, speed; };
struct Lane { s128 *v; s32 index; };
struct Data { u8 pad[0xAC]; f32 radius, height, gap, duration; };

/* matching device: shift the requested word down after the three EE delay slots. */
static inline f32 getLane(Vf v, s32 i)
{
    s128 t;
    f32 value;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    /* matching device: extract the selected lane as a scalar word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(t));
    return value;
}

extern "C" {
extern u8 boss_FireBall_vtable[];
extern const char D_006C27F0[], D_006C27F8[], D_006C2CA8[], D_006C2CB8[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0010D090(void *, Vec);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CEF4(void *, s32);
Vf func_00359D08();
void func_00105E98(Motion *, s32);
s128 func_0044BD80(s128, s32, f32);
extern Data *D_00631638;
}

#define AT(type, offset) (*(type *)(self + (offset)))

extern "C" void boss_FireBall_construct(u8 *self, s128 pos, s128 target, s32 value)
{
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C2CA8), pos, 6);
    AT(void *, 0) = boss_FireBall_vtable;
    AT(s32, 0x140) = value;
    /* matching device: keep the walking constructor pointer in s0. */
    register u8 *part asm("s0") = self + 0x150;
    for (s32 n = 2; n != -1; --n, part += 0xE0)
        func_0010D3DC(part);
    func_0010D530(self + 0x3F0);
    func_0010D530(self + 0x470);

    s128 *velocity = &AT(s128, 0x130);
    f32 radius = D_00631638->radius;
    f32 duration = D_00631638->duration;
    Vf random = func_00359D08();
    Vf step = __builtin_mips5900_vmulf(15, random, radius, random);
    step = __builtin_mips5900_vadd(15, (Vf)target, step, step);
    step = __builtin_mips5900_vsub(15, step, (Vf)pos, step);
    *velocity = (s128)__builtin_mips5900_vmulf(15, step, 1.0f / duration, step);

    Motion motion;
    motion.y = 0;
    motion.start = 0;
    motion.duration = 0;
    motion.speed = 0;
    motion.height = 0;
    motion.end = 0;
    Lane source = { &pos, 1 };
    motion.duration = D_00631638->duration;
    motion.height = D_00631638->height;
    motion.y = getLane((Vf)*source.v, source.index);
    func_00105E98(&motion, 1);
    f32 speed = motion.speed;
    Lane dest;
    dest.v = velocity;
    dest.index = 1;
    *velocity = func_0044BD80(*velocity, dest.index, speed);

    for (s32 i = 0; i < 3; ++i) {
        u8 *ctrl = self + i * 0xE0 + 0x150;
        func_0010D13C(ctrl, self, D_006C2CB8, 1, 1);
        func_0010D090(ctrl, vec(3, 3, 3, 0));
        func_0010CEF4(ctrl, 1);
    }
    func_0010CD14(self + 0x150);
    func_0010CD64(self + 0x230, 0.5f);
    func_0010CD64(self + 0x310, 1.0f);
    func_0010D6D4(self + 0x3F0, self, D_006C27F0, 0);
    func_0010D6D4(self + 0x470, self, D_006C27F8, 0);
    func_0010CD14(self + 0x3F0);
    AT(bool, 0x469) = false;
}
