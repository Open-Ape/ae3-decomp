#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 exposes the vf0 constant. */
typedef float Vf __attribute__((vector_size(16)));
register Vf unit asm("vf0");

/* Layouts inferred from the constructor calls and the identity matrix. */
struct Quads { s128 lo, hi; };
struct Name {
    /* matching device: written through a union member so the copy keeps the retail order. */
    union { s128 word[2]; char text[32]; };
    void set(const Quads &q) { word[0] = q.lo; word[1] = q.hi; }
};
extern "C" void func_00441F40(void *);
struct Matrix { s128 x, y, z, w; };

static inline Matrix Identity()
{
    /* matching device: keep the initialized matrix and its returned copy in separate slots. */
    Matrix tmp, m;
    func_00441F40(&tmp);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    tmp.w = w;
    tmp.y = y;
    tmp.x = x;
    tmp.z = z;
    m = tmp;
    return m;
}

extern "C" {
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void func_001043E8(void *, s32, s32);
void func_0010AEF4(void *);
void func_0010AF28(void *, void *, const char *, const Matrix &);
void func_0010B094(void *, s32);
void func_0010CD14(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_004432CC(void *);
/* matching device: the matched definition names only its first argument; this call passes two. */
void func_0010D1AC(void *, const char *);
/* matching device: the matched definitions declare the name argument as s32. */
void func_00275DD8(void *, const Name &);
void func_00275E64(void *, const Name &);
/* matching device: the matched definition names only its first argument; this call passes three. */
s32 func_00277138(void *, const Name &, const Name &);
extern u8 D_006315E8[], boss_White_vtable[];
extern const char D_006C2790[], D_006C2C40[], D_006C2C48[], D_006C2C58[], D_006C2C68[], D_006C2C78[];
extern const Quads D_006C2C00, D_006C2C20;
}

#define AT(type, offset) (*(type *)(self + (offset)))
#define BASE ((boss_bossBase *)self)

extern "C" void boss_White_construct(u8 *self)
{
    s128 origin = m2c_ee_vec4_bits(0, 0, 0, 0);
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C2C40), origin, 6);
    AT(void *, 0) = boss_White_vtable;
    AT(void *, 0x124) = boss_White_vtable + 0x6C;
    func_00441F40(self + 0x150);
    func_004432CC(self + 0x190);
    func_0010D3DC(self + 0x420);
    func_0010D530(self + 0x500);
    func_0010D530(self + 0x580);
    func_0010AEF4(self + 0x600);

    void *child = ::operator new(0x1F0);
    func_0010E4CC(child, self, Octaword_fromText(D_006C2C48), D_006315E8, 4);
    BASE->model = child;
    func_00275DD8(BASE->model, Octaword_fromText(D_006C2C48));
    func_00275E64(BASE->model, Octaword_fromText(D_006C2C48));

    *(s128 *)&BASE->origin = m2c_ee_vec4_bits(0, 100, 400, 0);
    *(s128 *)&BASE->direction = m2c_ee_vec4_bits(0, 0, 1, 0);
    *(s128 *)&BASE->scale = m2c_ee_vec4_bits(1, 1, 1, 0);
    func_0010D13C(self + 0x420, self, D_006C2C68, 8, 8);
    func_0010D1AC(self + 0x420, D_006C2C58);
    func_0010D6D4(self + 0x500, self, D_006C2790, 1);
    func_0010D6D4(self + 0x580, self, D_006C2C78, 0);
    AT(bool, 0x5F9) = false;
    func_0010CD14(self + 0x580);
    func_0010AF28(self + 0x600, self, D_006C2C58, Identity());
    func_0010B094(self + 0x600, 1);
    func_0010CD14(self + 0x420);
    {
        Name first, second;
        first.set(D_006C2C00);
        second.set(D_006C2C20);
        func_00277138(BASE->model, second, first);
    }
    func_001043E8(self, 2, 1);
    AT(s128, 0x140) = origin;
}
