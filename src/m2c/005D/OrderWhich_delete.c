#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK OrderWhich_vtable;
extern M2C_UNK Order_vtable;

/* Destroys the two orders between which this order chooses and frees the memory. */
void OrderWhich_delete(M2C_UNK **arg0) {
    void **temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &OrderWhich_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x70);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 0xC)(temp_t6);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x74);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Order_vtable;
    operator_delete(arg0);
}
