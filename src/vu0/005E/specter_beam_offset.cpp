#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register v4sf vz asm("vf0");

static inline s32 Eq128(u128 a, u128 b)
{
    s128 equal = m2c_ee_pceqw(a, b);
    u64 different = ~(u64)m2c_ee_ppach(0, equal);
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

/* Names are compared as two consecutive 16-byte values. */
struct Name {
    u128 words[2];
    s32 operator==(const Name &o) const { return Eq128(words[0], o.words[0]) && Eq128(words[1], o.words[1]); }
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Model;
/* Layout shared with HugeSpecterEntity_update. */
struct Obj {
    u8 pad[0x16C];
    Model *a, *b, *c;
    u8 pad178[0x190 - 0x178];
    void *state;
    u8 pad194[8];
    f32 lift;
    f32 speed;
    v4sf offset;
    u8 pad1C0[0x1F0 - 0x1C0];
    f32 phase;
};

extern "C" {
extern const char D_00718B08[], D_00718BB0[], D_00718C90[], D_00718CA0[];
void func_0037C0D8(const char *);
Name func_00378974(void *) throw();
Name Octaword_fromText(const char *) throw();
f32 func_0037B960(const char *, f32);
f32 fastSin(f32);
void func_00441F40(Rows *);
void func_00441F70(Rows *, const Rows *, const Rows *);
s32 func_0037EE30(Model *, Rows *, s32);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Rows operator*(const Rows &a, const Rows &b)
{
    Rows r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_005E13EC(Obj *self)
{
    func_0037C0D8(D_00718B08);
    if (func_00378974(self->state) == Octaword_fromText(D_00718BB0)) {
        self->lift += 1.0f;
        if (func_0037B960(D_00718C90, 0.0f) < self->lift)
            self->lift = func_0037B960(D_00718C90, 0.0f);
    } else {
        self->lift -= 1.0f;
        if (self->lift < 0.0f)
            self->lift = 0.0f;
    }
    f32 wave = func_0037B960(D_00718CA0, 0.0f) * fastSin(self->phase);
    Rows m = Translate(m2c_ee_vec4_bits(0.0f, self->lift, 0.0f, 1.0f)) * Translate((u128)self->offset)
        * Translate(m2c_ee_vec4_bits(0.0f, wave, 0.0f, 0.0f));
    func_0037EE30(self->a, &m, 2);
    func_0037EE30(self->b, &m, 2);
    func_0037EE30(self->c, &m, 2);
}
