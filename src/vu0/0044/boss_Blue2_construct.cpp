/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
// boss_Blue2_construct: constructor of an actor. Sets up the main table and its three interface tables, the members,
// the tuning values at +0x464, eleven named parts and two child models (+0xE0, +0x140). Field names are inferred
// from use.
#include "m2c_ee_packed.h"
#include "game/entity/boss_bossBase.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack four scalars with the EE packed-word helper. The s128 result sets the register order. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_vec4_bits(x, y, z, w);
}

struct Name { u128 a, b; };

/* Parts attached to the actor, at +0x98. */
struct PartList { s32 count; void *items[1]; };

extern "C" {
void boss_bossBase_construct_base(void *, const Name &, v4si, s32);
/* matching device: the matched definition takes the last argument as a byte. */
void func_001043E8(void *, s32, s32);
void func_00105300(void *);
void func_001081A8(void *, void *, void *);
s128 func_00108830();
void func_00108990(void *, f32);
/* matching device: the matched definition takes the third argument as a byte. */
void func_0010A24C(void *, void *, s32, f32);
void func_0010A6C8(void *);
void func_0010AA48(void *);
/* matching device: the matched definition takes the last argument as an integer address. */
void func_0010AA90(void *, void *, void *);
s32 func_0010B1AC();
void func_0010B234(void *);
/* matching device: the matched definition takes the owner and name as integer addresses. */
void func_0010D13C(void *, void *, void *, s32, s32);
void func_0010D3DC(void *);
void func_0010D530(void *);
/* matching device: the matched definition takes the owner as an integer address and the flag as a byte. */
void func_0010D6D4(void *, void *, void *, s32);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_0010EFE0(u8 *, const char *);
s32 func_0010F894(void *);
/* matching device: the matched definition takes the table as a pointer. */
s32 func_001C07A8(s32, s32);
s32 func_001C0810();
s32 func_00246F88(void *, s32);
/* matching device: the matched definition takes the name reference as an integer address. */
void func_00275DD8(void *, const Name &);
/* matching device: the matched definition takes the name reference as an integer address. */
void func_00275E64(void *, const Name &);
void func_002773BC(void *);
Name Octaword_fromText(const char *);
void func_004432CC(void *);
extern char D_0062FA80[], D_0062FB10[], boss_Blue2_vtable[], D_006A31C0[], D_006A3348[],
    D_006B8228[], D_006B83F8[], D_006B8B80[], D_006B8BD8[], D_006B8C20[],
    D_006B8C50[], D_006B8C70[], D_006B8C78[], D_006B8C88[], D_006B8C98[],
    D_006B8CA8[], D_006B8CB8[], D_006B8CC8[], D_006B8CD8[], D_006B8CE8[],
    D_006B8CF8[], D_006B8D10[], D_006B8D20[], D_006B8D38[], D_006B8D50[];
}

#define AT(type, off) (*(type *)(self + (off)))
#define BASE ((boss_bossBase *)self)

extern "C" void boss_Blue2_construct(u8 *self, s32 value)
{
    f32 zero = 0;

    boss_bossBase_construct_base(self, Octaword_fromText(D_006B8C70), (v4si)Vec4(zero, zero, zero, zero), 6);
    AT(void *, 0) = boss_Blue2_vtable;
    AT(void *, 0x124) = boss_Blue2_vtable + 0x78;
    AT(void *, 0x128) = boss_Blue2_vtable + 0xA4;
    AT(void *, 0x12C) = boss_Blue2_vtable + 0xB4;
    func_00105300(self + 0x150);
    func_0010AA48(self + 0x1B0);
    func_0010D3DC(self + 0x480);
    func_0010D3DC(self + 0x560);
    func_0010D530(self + 0x640);
    func_0010D530(self + 0x6C0);
    func_0010D530(self + 0x740);
    func_0010D530(self + 0x7C0);
    func_0010D530(self + 0x840);
    func_0010D530(self + 0x8C0);
    func_0010D530(self + 0x940);
    func_0010D530(self + 0x9C0);
    func_0010D530(self + 0xA40);
    AT(s128, 0xAD0) = 0;
    AT(s32, 0xAE0) = 0;
    AT(s32, 0xAE4) = 1;
    AT(f32, 0xAE8) = 1;
    AT(f32, 0xAEC) = 1;
    AT(s32, 0xAF0) = 0;
    AT(s32, 0xAF4) = 0;
    AT(s32, 0xAF8) = 0;
    AT(void *, 0xAC0) = D_006A31C0;
    AT(void *, 0xB00) = D_006A3348;
    AT(f32, 0xB04) = zero;
    AT(f32, 0xB0C) = zero;
    AT(f32, 0xB08) = zero;
    AT(bool, 0xB14) = false;
    AT(s32, 0xB10) = 0;
    func_004432CC(self + 0xB20);
    func_0010B234(self + 0xDB0);
    func_0010A6C8(self + 0xDB4);
    s32 table = func_00246F88(D_006B8B80, func_001C0810());
    f32 *cfg = (float *)func_001C07A8(table, func_0010B1AC());
    AT(f32, 0x474) = cfg[10];
    AT(f32, 0x464) = cfg[18];
    AT(f32, 0x468) = cfg[19];
    AT(f32, 0x46C) = cfg[20];
    AT(f32, 0x470) = cfg[21];
    func_0010D13C(self + 0x480, self, D_006B8C78, 0, 16);
    func_0010D13C(self + 0x560, self, D_006B8228, 1, 1);
    func_0010D6D4(self + 0x640, self, D_006B8C88, 1);
    func_0010D6D4(self + 0x6C0, self, D_006B8C98, 1);
    func_0010D6D4(self + 0x740, self, D_006B8CA8, 1);
    func_0010D6D4(self + 0x7C0, self, D_006B8CB8, 1);
    func_0010D6D4(self + 0x840, self, D_006B8CC8, 1);
    func_0010D6D4(self + 0x8C0, self, D_006B8CD8, 1);
    func_0010D6D4(self + 0x940, self, D_006B8CE8, 1);
    func_0010D6D4(self + 0x9C0, self, D_006B8CF8, 0);
    func_0010D6D4(self + 0xA40, self, D_006B8D10, 0);
    s128 near = Vec4(zero, zero, 800, zero);
    s128 far = Vec4(zero, zero, -1, zero);
    PartList *parts = (PartList *)(self + 0x98);
    parts->items[parts->count] = self + 0xB00;
    parts->count++;
    *(s128 *)&BASE->origin = near;
    *(s128 *)&BASE->direction = far;
    AT(bool, 0x83B) = true;
    u8 *a = (u8 *)::operator new(0x1F0);
    func_0010E4CC(a, self, Octaword_fromText(D_006B8BD8), D_0062FA80, 9);
    BASE->model = a;
    func_002773BC(a);
    func_00275DD8(((u8 *)BASE->model), Octaword_fromText(D_006B8C20));
    AT(s32, 0xAF8) = func_0010F894(((u8 *)BASE->model));
    u8 *b = (u8 *)::operator new(0x1F0);
    func_0010E4CC(b, self, Octaword_fromText(D_006B8D20), D_0062FB10, 9);
    AT(u8 *, 0x140) = b;
    func_00275E64(AT(u8 *, 0x140), Octaword_fromText(D_006B8D38));
    func_00275DD8(AT(u8 *, 0x140), Octaword_fromText(D_006B8D38));
    func_0010EFE0(((u8 *)BASE->model), D_006B83F8);
    func_0010EFE0(AT(u8 *, 0x140), D_006B83F8);
    v4sf t = (v4sf)func_00108830();
    t = __builtin_mips5900_vadd(15, t, *(v4sf *)&BASE->origin, t);
    AT(v4sf, 0x130) = __builtin_mips5900_vmulf(15, t, 0.5f, t);
    func_00108990(D_006B8D50, zero);
    func_001043E8(self, 1, 1);
    func_0010A24C(self + 0xB00, D_006B8C50, 1, AT(f32, 0x474));
    func_001081A8(self + 0xB00, self, self + 0x94);
    AT(f32, 0x144) = zero;
    BASE->f79 = true;
    BASE->f7A = true;
    AT(s32, 0x14C) = 0;
    func_0010AA90(self + 0x1B0, self, ((u8 *)BASE->model));
    AT(s32, 0x460) = value;
}
