#include "common.h"
#include "m2c_macros.h"

M2C_UNK AimList_clear();
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK operator_deleteArray(s32);
extern M2C_UNK AimList_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &AimList_vtable;
    AimList_clear(arg0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        operator_deleteArray(temp_t7);
    }
    if (release)
        operator_delete(arg0);
}

/* Clears the list of targets and frees its memory. */
void AimList_destruct_base(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

/* Clears the list of targets and frees its memory. */
void AimList_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

/* Destroys a target list with all its entries and frees its memory. */
void AimList_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
