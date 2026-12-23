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
/* Offsets inferred from the two position copies, lane references and effect stores. */
struct Lane {
    s128 *v;
    s32 index;
    u8 pad[8];
    f32 read() const;
    void write(f32 value);
};
struct Data { u8 gap[0x60]; f32 a, b, c, d; };
struct Effect {
    u8 pad[0xA0];
    f32 weight;
    u8 gap[4];
    bool active;
    u8 padA9[7];
    s128 start;
    s128 end;
    f32 scale;
    u8 padD4[0x30];
    f32 a, b, c;
    u8 pad110[6];
    bool flag, enabled;
    u8 pad118[8];
};

static inline f32 length(Vf v)
{
    Vf dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 value;
    /* matching device: read the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(dot));
    return __builtin_sqrtf(value);
}

extern "C" {
extern u8 boss_JanetWeapon_vtable[];
extern const char D_006C2E60[], D_006C3380[], D_006C3398[], D_006C3678[];
extern const char D_006C3EC0[], D_006C3ED0[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
u8 *func_00103E60(void *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
s32 func_00246F88(const char *, s32);
s32 func_0010B1AC();
Vf func_00359D08();
extern s64 D_006A2F28;
void func_00441F40(void *);
s32 func_001C3B5C();
Data *func_001C3AF4(s32, s32);
void func_0044BDCC(Lane *, s128 *, s32);
f32 func_0044BD5C(s128, s32);
s128 func_0044BD80(s128, s32, f32);
void func_0036F5F4(void *, s128, Vf, Vf, s32);
void func_00497420(Effect *);
void *RopeEntity_create(Effect *);
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

static inline s64 nextSerial() { return D_006A2F28++; }
inline f32 Lane::read() const { return func_0044BD5C(*v, index); }
inline void Lane::write(f32 value)
{
    /* matching device: move the clamped value before reloading the lane. */
    asm("" : "+f"(value) : : "memory");
    s32 i = index;
    s128 *p = v;
    *p = func_0044BD80(*p, i, value);
}

extern "C" void boss_JanetWeapon_construct(u8 *self, s128 start, s128 target, s32 owner, u8 spawn, f32 factor)
{
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C3EC0), vec(0, 0, 0, 0), 6);
    AT(void *, 0) = boss_JanetWeapon_vtable;
    AT(s32, 0x15C) = owner;
    func_00441F40(self + 0x1A0);
    func_00441F40(self + 0x1E0);
    /* matching device: retain the four empty member initializers. */
    for (s32 n = 3; n != -1; --n) {}
    /* matching device: keep the controller in s4 across effect setup. */
    register u8 *ctrl asm("s4") = self + 0x2B0;
    func_0010D3DC(ctrl);
    func_0010D530(self + 0x390);

    f32 minX = -115.0f, maxX = 115.0f, minZ = -65.0f, maxZ = 75.0f;
    const char *table = D_006C3380;
    s32 group = func_001C3B5C();
    s32 key = func_00246F88(table, group);
    Data *data = func_001C3AF4(key, func_0010B1AC());
    AT(f32, 0x2A0) = data->d;
    AT(f32, 0x2A4) = data->b;
    AT(f32, 0x2A8) = data->a;
    AT(f32, 0x2AC) = data->c;
    AT(s128, 0x140) = start;
    AT(s128, 0x130) = start;
    AT(s64, 0x298) = nextSerial();
    AT(s32, 0x290) = 0;
    AT(f32, 0x150) = AT(f32, 0x2A0);
    AT(f32, 0x158) = AT(f32, 0x2A4);
    AT(f32, 0x154) = 0;

    struct {
        Lane lanes[9] __attribute__((aligned(16)));
        Effect effect;
        s128 point;
    } work;
    s128 &point = work.point;
    point = target;
    Vf random = func_00359D08();
    Vf delta = __builtin_mips5900_vmulf(15, random, 20.0f, random);
    point = (s128)__builtin_mips5900_vadd(15, (Vf)target, delta, delta);

    func_0044BDCC(&work.lanes[0], &point, 0);
    func_0044BDCC(&work.lanes[1], &point, 0);
    work.lanes[0].write(minX >? work.lanes[1].read());
    func_0044BDCC(&work.lanes[2], &point, 0);
    func_0044BDCC(&work.lanes[3], &point, 0);
    work.lanes[2].write(maxX <? work.lanes[3].read());
    func_0044BDCC(&work.lanes[4], &point, 2);
    func_0044BDCC(&work.lanes[5], &point, 2);
    work.lanes[4].write(minZ >? work.lanes[5].read());
    func_0044BDCC(&work.lanes[6], &point, 2);
    func_0044BDCC(&work.lanes[7], &point, 2);
    f32 zLimit = maxZ <? work.lanes[7].read();
    s128 *zp = work.lanes[6].v;
    /* matching device: the last clamp loads the pointer before moving the result to f12. */
    register f32 value asm("$f12") = zLimit;
    asm("" : "+f"(value) : "r"(zp) : "memory");
    s32 i = work.lanes[6].index;
    /* matching device: leave the vector load in the call delay slot. */
    asm("" : "+r"(i) : : "memory");
    s128 zWord = *zp;
    *zp = func_0044BD80(zWord, i, value);
    func_0044BDCC(&work.lanes[8], &point, 1);
    s32 yIndex = work.lanes[8].index;
    s128 *yp = work.lanes[8].v;
    *yp = func_0044BD80(*yp, yIndex, 0.0f);

    Vf end = (Vf)point;
    Vf sum = __builtin_mips5900_vadd(15, end, (Vf)start, end);
    Vf middle = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    AT(s128, 0x170) = start;
    AT(Vf, 0x180) = end;
    AT(Vf, 0x190) = middle;
    f32 distance = length(middle);
    Vf rise = (Vf)vec(0, distance * 0.5f, distance * factor * 0.33333331f, 0);
    middle = __builtin_mips5900_vadd(15, middle, rise, middle);
    AT(Vf, 0x190) = middle;
    func_0036F5F4(self + 0x1A0, start, middle, end, 0);
    BASE->scenery = func_00103E60(self, D_006C3398, D_006C3ED0);

    Effect &effect = work.effect;
    func_00497420(&effect);
    effect.start = start;
    effect.flag = false;
    AT(void *, 0x160) = NULL;
    effect.weight = 0.96f;
    Vf lift = (Vf)vec(0, 20, 0, 0);
    effect.end = (s128)__builtin_mips5900_vadd(15, AT(Vf, 0x180), lift, lift);
    effect.scale = 1.2f;
    effect.a = 0.7f;
    /* matching device: set the first enable byte with t7 and reuse the value below. */
    register bool on asm("t7");
    asm("li %0,1\n\tsb %0,%1" : "=r"(on), "=m"(effect.enabled) : "m"(effect.a) : "memory");
    effect.active = on;
    effect.b = 1.0f;
    effect.c = 6.6f;
    if (spawn == 1) {
        /* matching device: keep t7 live through the spawn test. */
        asm("" : : "r"(on));
        AT(void *, 0x160) = RopeEntity_create(&effect);
    }
    /* matching device: end the controller pin after the conditional call. */
    asm("" : : "r"(ctrl));
    func_0010D13C(ctrl, self, D_006C2E60, 1, 1);
    func_0010D6D4(self + 0x390, self, D_006C3678, 0);
}
