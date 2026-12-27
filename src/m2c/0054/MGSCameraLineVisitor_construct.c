#include "common.h"
#include "m2c_macros.h"
extern s32 MGSCameraLineVisitor_vtable;

/* Prepares the search for the line points whose names start with the given camera name. */
void MGSCameraLineVisitor_construct(void *arg0, s32 arg1) {
    s32 var_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSCameraLineVisitor_vtable;
    var_t6 = 5;
    do {
        --var_t6;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s32 *, 0x70) = arg1;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
}
