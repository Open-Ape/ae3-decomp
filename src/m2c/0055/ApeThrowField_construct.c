#include "common.h"
#include "m2c_macros.h"
#include "game/minigames/ApeThrowField.h"

M2C_UNK ProcessList_construct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK ApeThrowField_vtable;
extern M2C_UNK ApeThrowFrameEnd_vtable;
extern M2C_UNK ApeThrowFrameScreen_vtable;
extern M2C_UNK ApeThrowFrameBegin_vtable;

/* Prepares the scene of Ape Throw with an empty process list and the three parts that begin, draw and end each picture. */
void ApeThrowField_construct(ApeThrowField *self) {
    void *var_s0;

    M2C_FIELD(self, s8 *, 4) = 0;
    self->vtable = &ApeThrowField_vtable;
    var_s0 = self;
    ProcessList_construct((u8 *)self + 0x8);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &ApeThrowFrameBegin_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &ApeThrowFrameScreen_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x14) = &ApeThrowFrameEnd_vtable;
    return;
}
