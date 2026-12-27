#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(s32);

/* Destructor copy for derived classes: frees the film records and the spare record. */
void FilmList_destruct_base(void *arg0) {
    operator_delete(M2C_FIELD(arg0, s32 *, 0xC));
    operator_delete(M2C_FIELD(arg0, s32 *, 0x10));
}
