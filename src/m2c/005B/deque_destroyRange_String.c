#include "common.h"
#include "m2c_macros.h"

M2C_UNK deque_incrementIterator_String();
M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();

/* Destroys all strings between two positions of a queue, without freeing the blocks. */
void deque_destroyRange_String(M2C_UNK *****arg0, M2C_UNK *****arg1) {
    u8 sp[0x10];
    M2C_UNK ****temp_a0;
    M2C_UNK ****var_s0;

    temp_a0 = *arg0;
    var_s0 = temp_a0;
    if (temp_a0 != *arg1) {
        do {
            string_Rep_M_dispose((u8 *)*var_s0 - 0xC, sp);
            allocator_destruct_Char(sp);
            allocator_destruct_base_Char(var_s0);
            deque_incrementIterator_String(arg0);
            var_s0 = *arg0;
        } while (var_s0 != *arg1);
    }
}
