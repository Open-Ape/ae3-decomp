#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };

/* Packs (x, y, z, w), forming the upper pair first. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}
/* matching device: the same vector with the lower pair formed first. */
static inline s128 packLate(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Field offsets read by the constructor; the names are inferred. */
struct Curves { u8 pad[0x28]; f32 v28; u8 pad2C[12]; f32 v38, v3C, v40, v44, v48; };
extern "C" {
void *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void boss_bossBase_construct_base(void *, Name *, s128, s32);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, Name *, void *, s32);
s32 func_00103E60(void *, const char *, const char *);
void func_001043E8(void *, s32, s32);
void func_00105300(void *);
void func_0010A7A4(void *);
void func_0010A7FC(void *, void *, const char *, void *, s32);
s32 func_0010B1AC();
void func_0010E024(void *, f32, f32, f32, void *, s32, const char *, void *);
void func_0010E10C(void *, void *, s32, const char *, void *, s32, s32, s32, s32);
void func_0010EFE0(void *, const char *);
void *func_0010F894(void *);
Curves *func_001C12D0(s32, s32);
s32 func_001C1338();
s32 func_00246F88(const char *, s32);
/* matching device: the names are passed by address; the definition takes a word. */
void func_00275DD8(void *, Name *);
void func_00275E64(void *, Name *);
void func_0027651C(void *, s32);
void func_004432CC(void *);
void boss_Weak_construct(void *, const char *, void *, s32);
void boss_Cannon_construct(void *, s128, f32);
void func_004548D0(void *);
extern u8 D_006302D8[], D_00630428[], D_00630448[], D_006A3298[], D_006A3390[], D_006A3DE8[], boss_GoliacHead_vtable[];
extern s32 D_006304AC, D_006304B0;
extern const char D_006BA9A8[], D_006BAC10[], D_006BAC20[], D_006BAC38[], D_006BAC48[], D_006BAC50[];
extern const char D_006BAC60[], D_006BAC70[], D_006BAC78[], D_006BAC80[], D_006BAC90[], D_006BACA0[], D_006BACA8[];
extern const f32 D_006BACB4;
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

/* Constructor: builds the tracks, models and hit entries of the object. */
extern "C" void boss_GoliacHead_construct(u8 *self)
{
    Name name;
    /* matching device: finish the origin before constructing the name. */
    register s128 origin asm("s0") = pack(0, 0, 0, 0);
    /* matching device: materialize the origin in its assigned register. */
    asm("" : "+r"(origin));
    s32 i = 2;
    u8 *control = self + 0x174;
    Octaword_fromText(&name, D_006BAC10);
    u8 *track = self + 0x260;
    boss_bossBase_construct_base(self, &name, origin, 6);
    AT(void *, 0) = boss_GoliacHead_vtable;
    AT(void *, 0x124) = boss_GoliacHead_vtable + 0x58;
    func_0010A7A4(control);
    func_00105300(self + 0x1E0);
    do {
        i--;
        func_0010D3DC(track);
        track += 0xE0;
    } while (i != -1);
    u8 *second = self + 0x500;
    s32 j = 2;
    do {
        j--;
        func_0010D3DC(second);
        second += 0xE0;
    } while (j != -1);
    f32 one = 1.0f;
    u8 *list = self + 0x94;
    u8 *entry = self + 0xE80;
    func_0010D3DC(self + 0x7A0);
    func_0010D3DC(self + 0x880);
    func_0010D3DC(self + 0x960);
    func_0010D3DC(self + 0xA40);
    func_0010D3DC(self + 0xB20);
    func_0010D530(self + 0xC00);
    func_0010D530(self + 0xC80);
    func_0010D530(self + 0xD00);
    func_0010D530(self + 0xD80);
    func_0010D530(self + 0xE00);
    AT(void *, 0xE80) = D_006A3390;
    AT(s32, 0xE84) = 0;
    AT(s32, 0xE88) = 0;
    AT(s32, 0xE8C) = 0;
    AT(s32, 0xE90) = 0;
    AT(void *, 0xEA0) = D_006A3298;
    AT(s128, 0xEB0) = (s128)0;
    AT(s32, 0xEC0) = 0;
    AT(s32, 0xEC4) = 1;
    AT(f32, 0xEC8) = one;
    AT(f32, 0xECC) = one;
    AT(s32, 0xED0) = 0;
    AT(f32, 0xED4) = 0;
    func_004432CC(self + 0xEE0);
    AT(void *, 0x1CC) = 0;
    AT(void *, 0x1D0) = 0;
    s32 index = func_00246F88(D_006BAC20, func_001C1338());
    Curves *curves = func_001C12D0(index, func_0010B1AC());
    AT(f32, 0x240) = curves->v38;
    AT(f32, 0x244) = curves->v48;
    AT(f32, 0x248) = curves->v3C;
    AT(f32, 0x24C) = curves->v40;
    AT(f32, 0x250) = curves->v44;
    AT(f32, 0x254) = curves->v28;
    func_004548D0(self);
    void *model = _Znwj(0x1F0);
    Octaword_fromText(&name, D_006BAC38);
    func_0010E4CC(model, self, &name, D_006302D8, 12);
    BASE->model = model;
    Octaword_fromText(&name, D_006BAC38);
    func_00275DD8(BASE->model, &name);
    Octaword_fromText(&name, D_006BAC38);
    func_00275E64(BASE->model, &name);
    ((u8 *)BASE->model)[0x176] = 0;
    *(s128 *)&BASE->direction = (s128)packLate(0, 0, one, 0);
    BASE->f79 = 1;
    BASE->f7A = 1;
    func_0010E10C(list, self, 0, D_006BAC48, self + 0x160, 1, 1, 0x80000001, 0x7FFFFFFF);
    func_0010E024(list, 0.1f, -D_006BACB4, D_006BACB4, self, 0, D_006BAC50, self + 0x12C);
    AT(f32, 0x12C) = 20.0f;
    func_0010A7FC(control, func_0010F894(BASE->model), D_006BAC60, D_006A3DE8, 4);
    func_001043E8(self, 3, 1);
    AT(f32, 0x170) = 0;
    s32 n = BASE->partCount; BASE->partCount = n + 1; u8 *slot = self + n * 4; *(void **)(slot + 0x9C) = entry;
    void *left = _Znwj(0x660);
    boss_Weak_construct(left, D_006BAC70, self, D_006304AC);
    AT(void *, 0x1B8) = left;
    void *right = _Znwj(0x660);
    boss_Weak_construct(right, D_006BAC78, self, D_006304B0);
    AT(void *, 0x1BC) = right;
    void *a = _Znwj(0x310);
    boss_Cannon_construct(a, pack(125.6f, -10.0f, 103.6f, 0), 0.0f);
    AT(void *, 0x1C4) = a;
    void *b = _Znwj(0x310);
    boss_Cannon_construct(b, pack(-125.6f, -10.0f, 103.6f, 0), 5.0f);
    AT(void *, 0x1C8) = b;
    AT(bool, 0x1B7) = 0;
    void *c = _Znwj(0x1F0);
    Octaword_fromText(&name, D_006BAC80);
    func_0010E4CC(c, self, &name, D_00630428, 2);
    AT(void *, 0x1CC) = c;
    func_0010EFE0(c, D_006BA9A8);
    func_0027651C(AT(void *, 0x1CC), 1);
    void *d = _Znwj(0x1F0);
    Octaword_fromText(&name, D_006BAC90);
    func_0010E4CC(d, self, &name, D_00630448, 2);
    AT(void *, 0x1D0) = d;
    func_0010EFE0(d, D_006BA9A8);
    func_0027651C(AT(void *, 0x1D0), 1);
    AT(s32, 0x1D4) = func_00103E60(self, D_006BACA0, D_006BACA8);
    AT(s32, 0x1D8) = 0;
    AT(s32, 0x1C0) = 0;
}
