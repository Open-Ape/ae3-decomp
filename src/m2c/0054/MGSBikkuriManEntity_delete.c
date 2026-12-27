#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();

extern M2C_UNK Entity_vtable;

extern s32 D_006931C8;
void MGSBikkuriManEntity_delete(void **arg0) {
    void *vt = &Entity_vtable;
    s32 z = 0;
    *arg0 = vt;
    D_006931C8 = z;
    operator_delete(arg0);
}
