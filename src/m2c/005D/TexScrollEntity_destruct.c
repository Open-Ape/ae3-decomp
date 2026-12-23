#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Entity_vtable;

void TexScrollEntity_destruct(M2C_UNK **arg0) {
    *arg0 = &Entity_vtable;
}
