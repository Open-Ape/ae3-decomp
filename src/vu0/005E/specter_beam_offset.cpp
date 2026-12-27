#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/HugeSpecterEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register v4sf vz asm("vf0");

/* Names are compared as two consecutive 16-byte values. */
struct Name {
    u128 words[2];
    s32 operator==(const Name &o) const { return sameName(words[0], o.words[0]) && sameName(words[1], o.words[1]); }
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Model;

extern "C" {
extern const char D_00718B08[], D_00718BB0[], D_00718C90[], D_00718CA0[];
void luaParam_setNamespace(const char *);
Name EntityStateMachine_getStateName(void *) throw();
Name Octaword_fromText(const char *) throw();
f32 luaParam_getNumber(const char *, f32);
f32 fastSin(f32);
void Matrix_construct(Rows *);
void Matrix_multiply(Rows *, const Rows *, const Rows *);
s32 EntityModel_setExtraMatrix(Model *, Rows *, s32);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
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
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Lets the three models of the giant Specter float and sway, and raises them during the laser attack; called in every
 * update. */
extern "C" void HugeSpecterEntity_updateHover(HugeSpecterEntity *self)
{
    luaParam_setNamespace(D_00718B08);
    if (EntityStateMachine_getStateName(self->states) == Octaword_fromText(D_00718BB0)) {
        self->lift += 1.0f;
        if (luaParam_getNumber(D_00718C90, 0.0f) < self->lift)
            self->lift = luaParam_getNumber(D_00718C90, 0.0f);
    } else {
        self->lift -= 1.0f;
        if (self->lift < 0.0f)
            self->lift = 0.0f;
    }
    f32 wave = luaParam_getNumber(D_00718CA0, 0.0f) * fastSin(self->wave);
    Rows m = Translate(m2c_ee_vec4_bits(0.0f, self->lift, 0.0f, 1.0f)) * Translate((u128)*(v4sf *)&self->sway)
        * Translate(m2c_ee_vec4_bits(0.0f, wave, 0.0f, 0.0f));
    EntityModel_setExtraMatrix((Model *)self->firstModel, &m, 2);
    EntityModel_setExtraMatrix((Model *)self->secondModel, &m, 2);
    EntityModel_setExtraMatrix((Model *)self->thirdModel, &m, 2);
}
