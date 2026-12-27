#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK XmlReader_construct_base();
extern M2C_UNK BookPlacement_vtable;

/* Makes the reader for the XML text that says where the model of a monkey and the camera stand in the monkey book. */
void BookPlacement_construct(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    XmlReader_construct_base(arg0);
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = -1;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &BookPlacement_vtable;
    M2C_FIELD(var_s0, s32 *, 0xC) = -1;
    Octaword_fromText(var_s0 + 0x80, NULL);
    return;
}
