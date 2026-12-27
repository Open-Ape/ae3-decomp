#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s32 D_006931C8;
extern M2C_UNK Entity_vtable;

void MGSBikkuriManEntity_destruct(M2C_UNK **arg0) {
    *arg0 = &Entity_vtable;
    D_006931C8 = 0;
}
