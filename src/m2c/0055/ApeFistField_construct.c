#include "common.h"
#include "m2c_macros.h"
#include "game/minigames/ApeFistField.h"

M2C_UNK ProcessList_construct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK ApeFistField_vtable;
extern M2C_UNK ApeFistFrameEnd_vtable;
extern M2C_UNK ApeFistFrameScreen_vtable;
extern M2C_UNK ApeFistFrameBegin_vtable;

/* Prepares the scene of Ape Fist with an empty process list and the three parts that begin, draw and end each picture. */
void ApeFistField_construct(ApeFistField *self) {
    void *var_s0;

    M2C_FIELD(self, s8 *, 4) = 0;
    self->vtable = &ApeFistField_vtable;
    var_s0 = self;
    ProcessList_construct((u8 *)self + 0x8);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &ApeFistFrameBegin_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &ApeFistFrameScreen_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x14) = &ApeFistFrameEnd_vtable;
    return;
}
