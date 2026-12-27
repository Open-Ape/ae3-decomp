#include "common.h"
#include "m2c_macros.h"

M2C_UNK TagHandler_construct_base(M2C_UNK **);
M2C_UNK tags_addHandler(M2C_UNK **);
M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK D_00698214;
extern M2C_UNK SoundTesterTagHandler_vtable;

/* Registers the handler for text tags that belongs to the sound tests, in the first frame. */
void SoundTester_addTagHandler(void) {
    M2C_UNK **temp_v0;

    if (M2C_FIELD(&D_00698214, u8 *, 1) == 0) {
        temp_v0 = operator_new(0x30);
        TagHandler_construct_base(temp_v0);
        *temp_v0 = &SoundTesterTagHandler_vtable;
        tags_addHandler(temp_v0);
        M2C_FIELD(&D_00698214, u8 *, 1) = 1U;
    }
}
