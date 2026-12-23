#include "common.h"
#include "m2c_macros.h"

M2C_UNK scePrintf(M2C_UNK *, s32);
extern M2C_UNK D_00728550;

void _ErrMessage(s32 arg0) {
    scePrintf(&D_00728550, arg0);
}
