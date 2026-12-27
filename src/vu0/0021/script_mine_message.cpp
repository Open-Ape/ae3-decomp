/* matching device: -mvu0-use-vf1-vf31 enables the VU moves. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register v4sf vz asm("vf0");

struct Rows {
    v2di x, y, z;
    v4sf w;
};
struct Matrix { s128 r[4]; };

struct Key {
    s128 low, high;
    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
};
/* World placement of a tag. Offsets follow the sibling script calls. */
struct Tag {
    u8 pad[0x20];
    s128 position, rotation;
};

extern "C" {
extern const char D_006E0AB8[], D_006E0AC0[], D_006E1E08[];
Key script_getName(void *, s32, const char *, const char *);
Tag *script_findPlacement(const Key *);
void Matrix_construct(void *);
void Matrix_multiply(Matrix *, const Rows *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void MGSMineEntity_create(const Key *, const char *, const Matrix *);
}

static inline void Translate(Rows *out, s128 t)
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
    /* matching device: publish the rows before filling the scratch copy. */
    out->x = (v2di)r0;
    out->y = r1;
    out->z = (v2di)r2;
    out->w = w;
    m.x = (v2di)r0;
    m.y = r1;
    m.z = (v2di)r2;
    m.w = w;
}

static inline Matrix QuatMatrix(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

extern "C" void script_new_ent_MGSMine(void *state)
{
    Key name = script_getName(state, 2, D_006E0AB8, 0);
    Key tagName = script_getName(state, 2, D_006E0AC0, 0);
    Tag *tag = script_findPlacement(&tagName);
    Matrix placement;
    {
        Rows position;
        Translate(&position, tag->position);
        Matrix rotation = QuatMatrix(tag->rotation);
        Matrix_construct(&placement);
        Matrix_multiply(&placement, &position, &rotation);
    }
    MGSMineEntity_create(&name, D_006E1E08, &placement);
}
