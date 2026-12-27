/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "game/entity/TieEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the identity rows. */
register Vec unit asm("vf0");

struct TieEntityJoint {
    void *owner;
    u8 pad[12];
    s128 position;
};

static inline u32 size(TieEntity *self) { return self->joints.end - self->joints.begin; }

struct Rows {
    v4si x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m)
    {
        v4si a = m.x, b = m.y, c = m.z;
        Vec d = m.w;
        x = a;
        y = b;
        z = c;
        w = d;
        return *this;
    }
};

extern "C" {
extern const s128 D_0071CD80;
extern const char D_0071CD90[];
extern char D_0071CCC0[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void Matrix_construct(Rows *);
void luaParam_setNamespaceFromEntity(TieEntity *);
s32 luaParam_getFlag(const char *);
}

static inline TieEntityJoint *&at(TieEntity *self, u32 i)
{
    if (i >= size(self))
        _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    TieEntityJoint **nodes = self->joints.begin;
    /* matching device: keep the index in the first saved register. */
    __asm__("" : "+r"(i));
    return nodes[i];
}

/* matching device: pack the offset from four float bit patterns, the low pair first. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 point(s128 p)
{
    /* matching device: supply the unit W lane using packed words. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

static inline Rows Translate(Vec t)
{
    Rows m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

/* Gives the transform of the first target: ten units below the last node of the chain. */
extern "C" bool TieEntity_getMatrix(TieEntity *self, s128 name, Rows *out)
{
    if (sameName(name, D_0071CD80)) {
        luaParam_setNamespaceFromEntity(self);
        if (luaParam_getFlag(D_0071CD90)) {
            Vec p = (Vec)point(at(self, size(self) - 1)->position);
            Vec offset = (Vec)pack(0.0f, -10.0f, 0.0f, 0.0f);
            *out = Translate(__builtin_mips5900_vadd(15, p, offset, p));
            return true;
        }
    }
    return false;
}
