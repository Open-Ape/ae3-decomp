#include "common.h"
#include "name_compare.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct Obj_001AF3CC {
    u8 pad0[0x24];
    void *unk20;
    u8 pad28[0x8];
    Matrix_00277E6C m;
    u8 pad70[0x702 - 0x70];
    bool on;
};

extern "C" const u128 D_006D4A00;
extern "C" const u128 D_006D4A10;
struct Name;
extern "C" Name D_00734B30;
extern "C" Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);

/* Gives out the matrix called target0 for aiming or the matrix called ride, where the monkey gets in; returns false
 * while the UFO is not active. */
extern "C" bool enemy_MonkeyUfo_getMatrix(Obj_001AF3CC *self, void *a1, void *a2, u128 key, Matrix_00277E6C *out)
{
    if (!self->on) {
        return false;
    }
    if (sameName(key, D_006D4A00)) {
        *out = self->m;
        return true;
    }
    if (sameName(key, D_006D4A10)) {
        *out = Puppet_markMatrixByName(self->unk20, D_00734B30);
        return true;
    }
    return false;
}
