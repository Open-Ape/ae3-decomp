/* matching device: enable VU0 register access with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

/* Four rows of an identity transform, followed by a two-quadword lookup key. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the homogeneous unit vector from vf0. */
register Vec vz asm("vf0");
typedef struct { s128 row[4]; } Matrix;
typedef struct { s128 a, b; } Name;
typedef struct Entry Entry;
struct Entry { s32 (**vt)(Entry *, s128, Matrix *); };
void func_00441F40(void *);
Name Octaword_fromText(const char *);
Entry *entities_find_0020B130(const Name *);
extern const char D_006C0100[];
extern s128 D_006C0FE0;

Matrix *boss_ShildSp_getWorldMatrix(Matrix *self)
{
    Matrix tmp;
    Name name;
    Entry *entry;
    s128 x, y, z, w;

    func_00441F40(&tmp);
    w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    y = m2c_ee_pcpyud(w, 0);
    x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);
    tmp.row[1] = y;
    tmp.row[3] = w;
    tmp.row[0] = x;
    tmp.row[2] = z;
    *self = tmp;
    name = Octaword_fromText(D_006C0100);
    entry = entities_find_0020B130(&name);
    if (entry)
        entry->vt[3](entry, D_006C0FE0, self);
    return self;
}
