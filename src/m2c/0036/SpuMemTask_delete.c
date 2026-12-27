#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK SpuMemTask_vtable;

/* Destroys a task for a block of sound memory and gives back its memory. */
void SpuMemTask_delete(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &SpuMemTask_vtable;
    operator_delete(M2C_FIELD(arg0, M2C_UNK ***, 0x14));
    CTask_destruct_base(arg0);
    operator_delete(arg0);
}
