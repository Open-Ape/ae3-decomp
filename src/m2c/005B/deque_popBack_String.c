#include "common.h"
#include "m2c_macros.h"

M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();

/* Removes the last line of a queue; used after a received command line has been copied. */
void deque_popBack_String(void *arg0) {
    u8 sp[0x10];
    s32 *temp_s0;
    s32 *temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 **, 0x18);
    temp_s0 = temp_t6 - 1;
    if (temp_t6 != M2C_FIELD(arg0, s32 *, 0x1C)) {
        M2C_FIELD(arg0, s32 **, 0x18) = temp_s0;
        string_Rep_M_dispose((u8 *)M2C_FIELD(temp_t6, s32 *, -4) - 0xC, sp);
        allocator_destruct_Char(sp);
        allocator_destruct_base_Char(temp_s0);
    } else {
        deque_popBackAux_String(arg0);
    }
}
