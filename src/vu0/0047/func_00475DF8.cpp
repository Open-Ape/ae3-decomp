#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { u128 a, b; };

/* matching device: EE ppacw for paired lanes */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Effect {
    u8 pad0[0xA8];
    s32 count;
    bool visible, enabled;
    u8 padAE[2];
    f32 inner, outer;
};

extern "C" {
Name func_0035AB88(const char *);
void func_00103AB0(void *, const Name &, s128, s32);
void func_00105300(void *);
void func_0010AEF4(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_004434BC(void *);
void func_00443490(void *);
void func_004432CC(void *);
s32 func_00208F2C(const Name &);
void func_00108EB0(void *);
void func_001094B8(void *);
void func_0010A6C8(void *);
void func_0010A6E8(void *);
void func_0010B234(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00108830();
f32 func_0036F548(void *, f32, f32);
void func_00477660(void *);
void func_00477768(void *);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_00275DD8(void *, const Name &);
void func_00275E64(void *, const Name &);
void func_00276320(void *, const Name &);
s32 func_0010F894(void *);
void func_0010EFE0(void *, const char *);
void func_0010A24C(void *, const char *, bool, f32);
void func_001081A8(void *, void *, void *);
void func_001043E8(void *, s32, s32);
void func_0010E024(void *, void *, s32, const char *, void *, f32, f32, f32);
extern u8 D_006A4DD0[], D_006A3348[], D_006A31C0[], D_006A3390[];
extern u8 D_00698E48[], D_00630CB0[], D_00630E70[];
extern u8 D_006310B8[], D_006310BC[], D_006310C0[];
extern const char D_006BF9E0[];
}

/* matching device: the largest EE float is a stored constant, not a literal. It is defined after the function,
 * so its value is not folded and the literals come first in the read-only data. */
struct Range { static const f32 limit; };

#define AT(type, off) (*(type *)(self + (off)))

static inline void append(u8 *self, void *member)
{
    void **members = &AT(void *, 0x9C);
    s32 n = AT(s32, 0x98);
    members[n] = member;
    AT(s32, 0x98) = n + 1;
}

static inline void initLimit(u8 *self, f32 low, f32 high, f32 value)
{
    AT(const void *, 0x2020) = D_006A3348;
    AT(f32, 0x2024) = low;
    AT(f32, 0x202C) = value;
    AT(f32, 0x2028) = high;
    AT(bool, 0x2034) = false;
    AT(s32, 0x2030) = 0;
}

static inline void initFollow(u8 *self)
{
    AT(s128, 0x20F0) = 0;
    AT(s32, 0x2100) = 0;
    AT(s32, 0x2104) = 1;
    AT(f32, 0x2108) = 1.0f;
    AT(f32, 0x210C) = 1.0f;
    AT(s32, 0x2110) = 0;
    AT(s32, 0x2114) = 0;
    AT(s32, 0x2118) = 0;
    AT(const void *, 0x20E0) = D_006A31C0;
}

static inline void initTween(u8 *self, f32 duration, f32 from, f32 to, f32 speed)
{
    AT(const void *, 0x2120) = D_006A3390;
    AT(f32, 0x2124) = duration;
    AT(f32, 0x2128) = from;
    AT(f32, 0x212C) = to;
    AT(f32, 0x2130) = speed;
}

extern "C" void func_00475DF8(u8 *self)
{
    func_00103AB0(self, func_0035AB88("Specter"), Vec4(0, 0, 0, 0), 6);
    AT(const void *, 0) = D_006A4DD0;
    AT(const void *, 0x124) = D_006A4DD0 + 0x80;
    AT(const void *, 0x128) = D_006A4DD0 + 0xAC;
    AT(const void *, 0x12C) = D_006A4DD0 + 0xD0;
    func_00105300(self + 0x140);
    func_0010AEF4(self + 0x200);
    func_0010D3DC(self + 0x360);
    func_0010D3DC(self + 0x440);
    s32 i;
    u8 *part = self + 0x520;
    for (i = 2; i != -1; --i, part += 0xE0) func_0010D3DC(part);
    part = self + 0x7C0;
    for (i = 2; i != -1; --i, part += 0xE0) func_0010D3DC(part);
    func_0010D3DC(self + 0xA60);
    func_0010D3DC(self + 0xB40);
    func_0010D530(self + 0xC20);
    func_0010D530(self + 0xCA0);
    func_0010D530(self + 0xD20);
    func_0010D530(self + 0xDA0);
    func_0010D530(self + 0xE20);
    func_0010D530(self + 0xEA0);
    func_0010D530(self + 0xF20);
    func_0010D530(self + 0xFA0);
    func_0010D530(self + 0x1020);
    func_0010D530(self + 0x10A0);
    func_0010D530(self + 0x1120);
    func_0010D530(self + 0x11A0);
    func_0010D530(self + 0x1220);
    func_0010D530(self + 0x12A0);
    func_0010D530(self + 0x1320);
    func_0010D530(self + 0x13A0);
    func_0010D530(self + 0x1420);
    func_0010D530(self + 0x14A0);
    func_0010D530(self + 0x1520);
    func_0010D530(self + 0x15A0);
    func_0010D530(self + 0x1620);
    func_0010D530(self + 0x16A0);
    func_0010D530(self + 0x1720);
    func_0010D530(self + 0x17A0);
    func_0010D530(self + 0x1820);
    func_0010D530(self + 0x18A0);
    func_0010D530(self + 0x1920);
    func_0010D530(self + 0x19A0);
    func_0010D530(self + 0x1A20);
    func_0010D530(self + 0x1AA0);
    func_0010D530(self + 0x1B20);
    func_0010D530(self + 0x1BA0);
    func_0010D530(self + 0x1C20);
    func_0010D530(self + 0x1CA0);
    func_0010D530(self + 0x1D20);
    func_0010D530(self + 0x1DA0);
    func_0010D530(self + 0x1E20);
    func_0010D530(self + 0x1EA0);
    func_0010D530(self + 0x1F20);
    func_004434BC(self + 0x1FA0);
    initLimit(self, 0, 0, 0);
    func_00443490(self + 0x2040);
    func_00443490(self + 0x2090);
    initFollow(self);
    initTween(self, 0, 0, 0, 0);
    u8 *shape = self + 0x2140;
    for (s32 i = 2; i != -1; --i, shape += 0x50) func_00443490(shape);
    func_004432CC(self + 0x2230);
    f32 step = 0.1f;
    AT(s32, 0x24C0) = func_00208F2C(func_0035AB88("specter02"));
    func_00108EB0(self + 0x24D0);
    func_001094B8(self + 0x28E0);
    func_0010A6C8(self + 0x2D70);
    func_0010B234(self + 0x2D90);
    AT(s128, 0x2DD0) = func_0044BD3C(0, 0, 30.0f, 0);
    AT(s128, 0x2DB0) = func_00108830();
    AT(f32, 0x2DC0) = func_0036F548(D_00698E48, 0, 100.0f);
    func_00477660(self);
    append(self, self + 0x1FA0);
    append(self, self + 0x2020);
    append(self, self + 0x2040);
    append(self, self + 0x2090);
    append(self, self + 0x2120);
    append(self, self + 0x2140);
    append(self, self + 0x2190);
    append(self, self + 0x21E0);
    AT(s128, 0xF0) = Vec4(0, AT(f32, 0x300), 0, 0);
    AT(f32, 0x2124) = 1.0f;
    AT(f32, 0x2128) = 0;
    {
        Effect *body = (Effect *)::operator new(0x1F0);
        func_0010E4CC(body, self, func_0035AB88("bos_sp2_body"), D_00630CB0, 28);
        AT(Effect *, 0xE0) = body;
    }
    func_00275DD8(AT(Effect *, 0xE0), func_0035AB88("col_sp2_body"));
    func_00275E64(AT(Effect *, 0xE0), func_0035AB88("col_sp2_body"));
    AT(s32, 0x2118) = func_0010F894(AT(Effect *, 0xE0));
    {
        Effect *chair = (Effect *)::operator new(0x1F0);
        func_0010E4CC(chair, self, func_0035AB88("bos_sp2_chair"), D_00630E70, 22);
        AT(Effect *, 0x130) = chair;
    }
    func_00275DD8(AT(Effect *, 0x130), func_0035AB88("col_sp2_chair"));
    func_00275E64(AT(Effect *, 0x130), func_0035AB88("col_sp2_chair"));
    AT(Effect *, 0x130)->count = 100;
    func_0010EFE0(AT(Effect *, 0xE0), D_006BF9E0);
    func_0010EFE0(AT(Effect *, 0x130), D_006BF9E0);
    AT(bool, 0x79) = true;
    AT(bool, 0x7A) = true;
    func_00477768(self);
    f32 size = AT(f32, 0x2FC);
    AT(s128, 0x110) = Vec4(size, size, size, 0);
    AT(bool, 0x1B0) = true;
    AT(bool, 0x1D8) = true;
    func_0010A24C(self + 0x2020, "specterHP", false, AT(f32, 0x2F4));
    func_001081A8(self + 0x2020, self, self + 0x94);
    func_001043E8(self, 1, 1);
    func_0010A6E8(self + 0x2D70);
    AT(s32, 0x2F0) = 2;
    AT(Effect *, 0xE0)->enabled = true;
    AT(Effect *, 0xE0)->visible = true;
    AT(f32, 0x1F0) = 0;
    func_00276320(AT(Effect *, 0xE0), func_0035AB88("mark_sp_waist"));
    AT(Effect *, 0xE0)->outer = 160.0f;
    AT(Effect *, 0xE0)->inner = 10.0f;
    func_0010E024(self + 0x94, self, 0, "\xE8\x90\xBD\xE4\xB8\x8B\xE5\xBE\x85\xE3\x81\xA1", D_006310B8, step, -Range::limit, Range::limit);
    func_0010E024(self + 0x94, self, 0, "\xE4\xBD\x93\xE5\xBD\x93\xE3\x81\x9F\xE3\x82\x8A\xE3\x81\xAE\xE9\x9A\x99", D_006310BC, step, -Range::limit, Range::limit);
    func_0010E024(self + 0x94, self, 0, "\xE5\xBA\x8A\xE4\xB8\x8A\xE6\x98\x87", D_006310C0, step, -Range::limit, Range::limit);
}

const f32 Range::limit = 6.80564693e38f;
