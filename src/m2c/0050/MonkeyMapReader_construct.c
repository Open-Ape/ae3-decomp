#include "common.h"
#include "m2c_macros.h"

M2C_UNK XmlReader_construct_base();
extern M2C_UNK MonkeyMapReader_vtable;

/* Makes the reader for the file of the monkeys with an empty list. */
void MonkeyMapReader_construct(void *arg0) {
    u8 scratch[16];
    void *var_s0;

    var_s0 = arg0;
    XmlReader_construct_base(arg0);
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &MonkeyMapReader_vtable;
    M2C_FIELD(var_s0, s32 *, 0x54) = 0;
    M2C_FIELD(var_s0, s32 *, 0x58) = 0;
    return;
}
