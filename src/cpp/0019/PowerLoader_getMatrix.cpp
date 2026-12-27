#include "common.h"
#include "name_compare.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct Obj_0019E7BC {
    u8 pad0[0x20];
    void *unk20;
    u8 pad24[0xC];
    Matrix_00277E6C m;
};

extern "C" const u128 D_006D2AB0;
extern "C" const u128 D_006D2AC0;
struct Name;
extern "C" Name D_00733630;
extern "C" Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);

/* Gives out the matrix called target0 for aiming or the matrix called ride, where the monkey gets in; returns false
 * for every other name. */
extern "C" bool PowerLoader_getMatrix(Obj_0019E7BC *self, void *a1, u128 key, Matrix_00277E6C *out)
{
    if (sameName(key, D_006D2AB0)) {
        *out = self->m;
        return true;
    }
    if (sameName(key, D_006D2AC0)) {
        *out = Puppet_markMatrixByName(self->unk20, D_00733630);
        return true;
    }
    return false;
}
