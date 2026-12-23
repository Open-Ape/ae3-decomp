/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// func_00442374: constructor of an actor. Sets up the three interface tables, the base at +0x10 and the members, builds
// three child models (+0xF0, +0x210, +0x214), picks the first threshold below the voice progress and starts the curve
// at +0x2090. Field names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf F(u128 a) { return (v4sf)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v4sf a) { return (u128)a; }

static inline u128 Add(u128 a, u128 b)
{
    v4sf t = F(a);
    return Q(__builtin_mips5900_vadd(15, t, F(b), t));
}

struct Name { u128 a, b; };

/* A child model. Only the fields set here are named. */
struct Entity {
    u8 pad[0xAC];
    bool visible, unkAD;
    f32 unkB0, unkB4;
    u8 padB8[0x138];
};

extern "C" void func_00441F40(void *);
struct Matrix {
    f32 m[4][4] __attribute__((aligned(16)));
    Matrix() { func_00441F40(this); }
};
struct Curve {
    Matrix a, b;
    s64 w[6];
};

extern "C" {
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, u128, s32);
s32 func_001043E8(void *, s32, s32);
void func_00105300(void *);
void func_001081A8(void *, void *, void *);
void func_0010A24C(void *, const char *, bool, f32);
void func_0010A6C8(void *);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010AA48(void *);
void func_0010AA90(void *, void *, void *);
void func_0010B1F0(s32);
void func_0010B234(void *);
void func_0010C6E4(void *);
void func_0010CD14(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_0010EFE0(void *, const char *);
s32 func_0010F894(void *);
s32 func_00208F2C(const Name &);
void func_00275DD8(void *, const Name &);
void func_00276320(void *, const Name &);
void func_002773BC(void *);
void func_0036F5F4(void *, u128, u128, u128, s32);
void func_004432CC(void *);
void func_00443490(void *);
void func_004434BC(void *);
void func_00443BBC(void *);
void func_00444004(void *);
extern u8 D_0062F900[], D_0062FBE0[], D_0062FD60[];
extern s32 D_00630220;
extern s64 D_006A2F28;
extern u8 D_006A3010[], D_006A3158[], D_006A3188[], D_006A3198[], D_006A31C0[], D_006A3348[], D_006A3390[], D_006A34F0[];
extern const char D_006B82F0[], D_006B8BC8[], D_006B8BD0[], D_006B8BD8[], D_006B8BE8[], D_006B8BF8[], D_006B8C08[],
    D_006B8C20[], D_006B8C30[], D_006B8C40[], D_006B8C50[], D_006B8C58[];
extern bool D_0072DBDC;
}

inline void *operator new(unsigned int, void *p) { return p; }

/* Three empty records at +0x1BC0. */
struct Slot {
    void *table;
    s32 a, b, c, d;
    Slot() : table(D_006A3390), a(0), b(0), c(0), d(0) {}
};
struct Slots { Slot s[3]; };

static inline s64 nextSerial() { return D_006A2F28++; }

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define OFFSET(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define OFFSET(offset) (offset)
#endif

#define AT(type, off) (*(type *)(self + OFFSET(off)))

/* Adds a part to the list at +0xA8. */
static inline void Append(u8 *self, void *part)
{
    void **items = (void **)(self + OFFSET(0xAC));
    s32 n = AT(s32, 0xA8);
    items[n] = part;
    AT(s32, 0xA8) = n + 1;
}

extern "C" void func_00442374(u8 *self)
{
#ifndef VERSION_SCPS_15096
    AT(void *, 0) = D_006A3158;
    AT(void *, 4) = D_006A3188;
    AT(void *, 8) = D_006A3198;
#endif
    boss_bossBase_construct_base(self + OFFSET(0x10), Octaword_fromText(D_006B8BC8), Vec4(0, 0, 0, 0), 6);
#ifdef VERSION_SCPS_15096
    *(void **)self = D_006A3010;
    *(void **)(self + 0x124) = D_006A3010 + 0x84;
    *(void **)(self + 0x128) = D_006A3010 + 0xB0;
    *(void **)(self + 0x12C) = D_006A3010 + 0xC0;
#else
    AT(void *, 0) = D_006A3010;
    AT(void *, 4) = D_006A3010 + 0x70;
    AT(void *, 8) = D_006A3010 + 0x80;
    AT(void *, 0x10) = D_006A3010 + 0xA4;
#endif
    func_00105300(self + OFFSET(0x240));
    func_0010AA48(self + OFFSET(0x2B0));
    func_0010D3DC(self + OFFSET(0x570));
    func_0010D3DC(self + OFFSET(0x650));
    func_0010D3DC(self + OFFSET(0x730));
    func_0010D3DC(self + OFFSET(0x810));
    func_0010D3DC(self + OFFSET(0x8F0));
    func_0010D3DC(self + OFFSET(0x9D0));
    func_0010D3DC(self + OFFSET(0xAB0));
    func_0010D3DC(self + OFFSET(0xB90));
    func_0010D3DC(self + OFFSET(0xC70));
    func_0010D3DC(self + OFFSET(0xD50));
    func_0010D3DC(self + OFFSET(0xE30));
    func_0010D3DC(self + OFFSET(0xF10));
    func_0010C6E4(self + OFFSET(0xFF0));
    AT(void *, 0xFF0) = D_006A34F0;
    func_0010D530(self + OFFSET(0x1040));
    func_0010D530(self + OFFSET(0x10C0));
    func_0010D530(self + OFFSET(0x1140));
    func_0010D530(self + OFFSET(0x11C0));
    func_0010D530(self + OFFSET(0x1240));
    func_0010D530(self + OFFSET(0x12C0));
    func_0010D530(self + OFFSET(0x1340));
    func_0010D530(self + OFFSET(0x13C0));
    func_0010D530(self + OFFSET(0x1440));
    func_0010D530(self + OFFSET(0x14C0));
    func_0010D530(self + OFFSET(0x1540));
    func_0010D530(self + OFFSET(0x15C0));
    func_0010D530(self + OFFSET(0x1640));
    func_0010D530(self + OFFSET(0x16C0));
    func_0010D530(self + OFFSET(0x1740));
    func_0010D530(self + OFFSET(0x17C0));
    func_0010D530(self + OFFSET(0x1840));
    func_0010D530(self + OFFSET(0x18C0));
    func_0010D530(self + OFFSET(0x1940));
    func_0010D530(self + OFFSET(0x19C0));
    func_0010D530(self + OFFSET(0x1A40));
    func_0010D530(self + OFFSET(0x1AC0));
    func_0010D530(self + OFFSET(0x1B40));
    new (self + OFFSET(0x1BC0)) Slots;
    func_004434BC(self + OFFSET(0x1C00));
    AT(void *, 0x1C80) = D_006A3348;
    {
        f32 zero = 0;
        AT(f32, 0x1C84) = zero;
        AT(f32, 0x1C8C) = zero;
        AT(f32, 0x1C88) = zero;
    }
    AT(bool, 0x1C94) = false;
    AT(s32, 0x1C90) = 0;
    AT(u128, 0x1CB0) = 0;
    AT(s32, 0x1CC0) = 0;
    AT(s32, 0x1CC4) = 1;
    AT(f32, 0x1CC8) = 1;
    AT(f32, 0x1CCC) = 1;
    AT(s32, 0x1CD0) = 0;
    AT(s32, 0x1CD4) = 0;
    AT(s32, 0x1CD8) = 0;
    AT(void *, 0x1CA0) = D_006A31C0;
    func_0010A6C8(self + OFFSET(0x1CE0));
    func_00443490(self + OFFSET(0x1D00));
    func_004432CC(self + OFFSET(0x1DE0));
    AT(s32, 0x2070) = func_00208F2C(Octaword_fromText(D_006B8BD0));
    func_0010B234(self + OFFSET(0x2074));
    func_00441F40(self + OFFSET(0x2090));
    func_00441F40(self + OFFSET(0x20D0));
    func_00444004(self);
    AT(bool, 0x89) = true;
    AT(bool, 0x8A) = true;
    Append(self, self + OFFSET(0x1BC0));
    Append(self, self + OFFSET(0x1BD4));
    Append(self, self + OFFSET(0x1BE8));
    Append(self, self + OFFSET(0x1C00));
    Append(self, self + OFFSET(0x1C80));
    Append(self, self + OFFSET(0x1D00));

    Entity *first = (Entity *)::operator new(0x1F0);
    func_0010E4CC(first, self + OFFSET(0x10), Octaword_fromText(D_006B8BD8), D_0062F900, 0x18);
    AT(Entity *, 0xF0) = first;
    func_0010EFE0(first, D_006B82F0);
    func_002773BC(AT(Entity *, 0xF0));
    AT(Entity *, 0xF0)->visible = false;
    AT(s32, 0x1CD8) = func_0010F894(AT(Entity *, 0xF0));

    Entity *second = (Entity *)::operator new(0x1F0);
    func_0010E4CC(second, self + OFFSET(0x10), Octaword_fromText(D_006B8BE8), D_0062FBE0, 0x18);
    AT(Entity *, 0x210) = second;
    func_0010EFE0(second, D_006B82F0);
    AT(Entity *, 0x210)->visible = false;

    Entity *third = (Entity *)::operator new(0x1F0);
    func_0010E4CC(third, self + OFFSET(0x10), Octaword_fromText(D_006B8BF8), D_0062FD60, 0x17);
    AT(Entity *, 0x214) = third;
    func_0010EFE0(third, D_006B82F0);
    AT(Entity *, 0x214)->unkAD = true;
    AT(Entity *, 0x214)->visible = true;
    func_00276320(AT(Entity *, 0x214), Octaword_fromText(D_006B8C08));
    AT(Entity *, 0x214)->unkB0 = 12.0f;
    AT(Entity *, 0x214)->unkB4 = 200.0f;
    func_00275DD8(AT(Entity *, 0xF0), Octaword_fromText(D_006B8C20));
    func_00275DD8(AT(Entity *, 0x210), Octaword_fromText(D_006B8C30));
    func_00275DD8(AT(Entity *, 0x214), Octaword_fromText(D_006B8C40));
    func_0010A24C(self + OFFSET(0x1C80), D_006B8C50, !D_0072DBDC, AT(f32, 0x1D50));
    D_0072DBDC = false;

    /* matching device: the constant is set before the branches, so it gets its register late. */
    f32 depth = 230;
    f32 ratio = AT(f32, 0x1C84) / AT(f32, 0x1C8C);
    if (AT(f32, 0x1DBC) < ratio) {
        AT(f32, 0x1DB8) = AT(f32, 0x1DBC);
        D_00630220 = 0;
    } else if (AT(f32, 0x1DC0) < ratio) {
        AT(f32, 0x1DB8) = AT(f32, 0x1DC0);
        D_00630220 = 1;
    } else if (AT(f32, 0x1DC4) < ratio) {
        AT(f32, 0x1DB8) = AT(f32, 0x1DC4);
        D_00630220 = 2;
    } else {
        AT(f32, 0x1DB8) = -1;
    }
    func_001081A8(self + OFFSET(0x1C80), self + OFFSET(0x10), self + OFFSET(0xA4));

    u128 start, end, middle;
    {
        /* matching device: shared constants, and stores in this order for the retail schedule. */
        f32 zero = 0, one = 1;
        start = Vec4(zero, zero, depth, zero);
        end = Add(start, Vec4(zero, zero, -100, zero));
        middle = Add(start, Vec4(zero, zero, -200, zero));
        AT(u128, 0x140) = start;
        AT(u128, 0x1D10) = Vec4(zero, zero, zero, zero);
        AT(u128, 0x200) = Vec4(zero, zero, zero, zero);
        AT(u128, 0x150) = Vec4(zero, zero, zero, zero);
        AT(u128, 0x160) = Vec4(zero, zero, zero, zero);
        AT(u128, 0x1C0) = Vec4(zero, zero, -1, zero);
        AT(f32, 0x180) = zero;
        AT(u128, 0x170) = Vec4(zero, zero, zero, zero);
        AT(u128, 0x1D0) = Vec4(zero, zero, -1, zero);
        AT(f32, 0x1D20) = zero;
        AT(f32, 0x2144) = one;
        AT(u128, 0x110) = Vec4(zero, zero, -1, zero);
        AT(f32, 0x2140) = one;
    }
    {
        Curve curve;
        func_0036F5F4(&curve, start, end, middle, 0);
        AT(Curve, 0x2090) = curve;
    }
    f32 zero = 0;
    u128 point = Vec4(zero, zero, 300, zero);
    AT(u128, 0x140) = point;
    AT(bool, 0x2190) = false;
    AT(f32, 0x2168) = zero;
    AT(f32, 0x2148) = zero;
    AT(u128, 0x100) = Add(Add(point, Q(AT(v4si, 0x150))), AT(u128, 0x160));
    AT(Name, 0x220) = Octaword_fromText(D_006B8C58);
    func_00443BBC(self);
    func_0010A73C(self + OFFSET(0x1CE0), 1);
    func_0010A744(self + OFFSET(0x1CE0), 1);
    AT(f32, 0x2A0) = zero;
    AT(s32, 0x2A4) = nextSerial();
    func_001043E8(self + OFFSET(0x10), 3, 1);
    AT(s32, 0x2A8) = 0;
    AT(bool, 0x564) = false;
    func_0010AA90(self + OFFSET(0x2B0), self + OFFSET(0x10), AT(Entity *, 0xF0));
    func_0010CD14(self + OFFSET(0x1040));
    func_0010B1F0(1);
}
