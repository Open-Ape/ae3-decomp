#include "game/entity/boss_bossBase.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vf __attribute__((vector_size(16)));
typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

/* The curve's two matrices, two cached vectors and four words occupy 0xB0 bytes. */
struct Curve {
    s128 matrix[2][4];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
};
struct Data { u8 pad[0x34]; f32 f34, f38; u8 gap3C[0x30]; f32 f6C, f70, f74; };
struct Node { u8 pad[0x30]; u8 enabled; };
struct Part { u8 pad[0xE0]; };
struct Sound { u8 pad[0x80]; };

/* Layout inferred from the component initialization calls and the copied values. */
struct boss_Missile_006A5180 : boss_bossBase {
    u8 gap124[0x150 - 0x124];
    s64 serial;
    Node *node158, *node15C;
    u8 gap160[0x10];
    Curve arc;
    s128 target;
    u8 gap230[0x10];
    s32 value;
    f32 f244, f248, f24C, f250, f254;
    u8 gap258[8];
    Part part;
    Sound sounds[3];

    boss_Missile_006A5180();
};

extern "C" {
extern u8 boss_Missile_006A5180_vtable[];
extern s64 D_006A2F28;
extern const char D_006BF858[], D_006BF9E8[], D_006C0298[], D_006C03D0[];
extern const char D_006C0580[], D_006C0598[], D_006C05A8[], D_006C0F08[];
extern const char D_006C0F20[], D_006C0F38[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(boss_Missile_006A5180 *, const Name &, Vf, s32);
/* matching device: the caller uses the result through its own type. */
Node *func_00103E60(boss_Missile_006A5180 *, const char *, const char *);
/* matching device: argument types as this caller passes them. */
void func_001043E8(boss_Missile_006A5180 *, s32, s32);
/* matching device: pointer types of this caller. */
void func_0010CD14(void *);
/* matching device: argument types as this caller passes them. */
void func_0010CEF4(Part *, s32);
/* matching device: argument types as this caller passes them. */
void func_0010D13C(Part *, boss_Missile_006A5180 *, const char *, s32, s32);
/* matching device: pointer types of this caller. */
void func_0010D3DC(Part *);
void func_0010D530(Sound *);
/* matching device: argument types as this caller passes them. */
void func_0010D6D4(Sound *, boss_Missile_006A5180 *, const char *, s32);
/* matching device: the caller uses the result through its own type. */
Data *func_001C2A68(s32, s32);
s32 func_001C2AD0();
/* matching device: pointer types of this caller. */
s32 func_00246F88(const char *, s32);
/* matching device: argument types as this caller passes them. */
void func_0036F6DC(Curve *, s128, s128, s128, s128, s32);
/* matching device: pointer types of this caller. */
void func_00441F40(void *);
}

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vf vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vf)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 withY(s128 pos, f32 y)
{
    Pair low;
    /* matching device: insert Y without disturbing X or the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    Pair high = __builtin_mips5900_pcpyud((Pair)pos, (Pair)pos);
    return (s128)__builtin_mips5900_pcpyld(high, low);
}

static inline s128 scale(Vec v, f32 f)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vf)v, f, (Vf)v);
}

static inline s128 add(s128 a, Vec b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vf)a, (Vf)b, (Vf)a);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void boss_Missile_006A5180_construct(boss_Missile_006A5180 *self, s128 pos, s128 target, s32 value)
{
    Vf zero = vec(0, 0, 0, 0);
    boss_bossBase_construct_base(self, Octaword_fromText(D_006BF9E8), zero, 6);
    *(void **)self = boss_Missile_006A5180_vtable;
    self->serial = nextSerial();
    func_00441F40(self->arc.matrix[0]);
    func_00441F40(self->arc.matrix[1]);
    func_0010D3DC(&self->part);
    func_0010D530(&self->sounds[0]);
    func_0010D530(&self->sounds[1]);
    func_0010D530(&self->sounds[2]);

    Data *data = func_001C2A68(func_00246F88(D_006C03D0, func_001C2AD0()), 0);
    self->target = target;
    *(s128 *)&self->origin = pos;
    self->f244 = data->f74;
    self->f248 = data->f70;
    self->f24C = data->f6C;
    self->f250 = data->f38;
    self->f254 = data->f34;
    func_0010D13C(&self->part, self, D_006BF858, 1, 1);
    func_0010CD14(&self->part);
    func_0010CEF4(&self->part, 1);
    func_0010D6D4(&self->sounds[0], self, D_006C0580, 0);
    func_0010D6D4(&self->sounds[1], self, D_006C0598, 0);
    func_0010D6D4(&self->sounds[2], self, D_006C05A8, 0);
    func_001043E8(self, 2, 1);

    self->scenery = func_00103E60(self, D_006C0298, D_006C0F08);
    self->node158 = func_00103E60(self, D_006C0298, D_006C0F20);
    self->node15C = func_00103E60(self, D_006C0298, D_006C0F38);
    self->node158->enabled = 0;
    self->node15C->enabled = 0;

    /* matching device: two quadword copies and the float view of zero keep the three products by 3 apart. */
    s128 step = (s128)zero;
    s128 offset = (s128)zero;
    s128 ground = withY(pos, 0);
    s128 high = withY(pos, 100);
    s128 second = add(ground, (Vec)scale((Vec)offset, 3));
    s128 first = add(pos, (Vec)offset);
    s128 third = add(ground, (Vec)scale((Vec)scale((Vec)step, 3), 4));
    s128 last = add(high, (Vec)scale((Vec)scale((Vec)zero, 3), 0));
    Curve arc;
    func_00441F40(arc.matrix[0]);
    func_00441F40(arc.matrix[1]);
    func_0036F6DC(&arc, first, second, third, last, 0);
    self->arc = arc;
    self->value = value;
    func_0010CD14(&self->sounds[1]);
}
