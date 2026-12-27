#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK **operator_new();
M2C_UNK list_construct_HitTest();

/* Makes an empty list for the running attacks of the player. */
void HitList_construct(M2C_UNK ***arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(4);
    list_construct_HitTest(temp_v0, sp);
    *arg0 = temp_v0;
}
