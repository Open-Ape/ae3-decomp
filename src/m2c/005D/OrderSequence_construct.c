#include "common.h"
#include "m2c_macros.h"

void OrderTarget_construct();
extern M2C_UNK Order_vtable;
extern M2C_UNK OrderSequence_vtable;

/* Fills a sequence with its number of rounds and up to 32 orders; unused places are 0. */
void OrderSequence_construct(void *arg0, s32 *arg1) {
    s32 temp_t7;
    u32 var_t4;
    void *temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &Order_vtable;
    OrderTarget_construct(arg0 + 0x10);
    M2C_FIELD(arg0, void **, 0x40) = NULL;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &OrderSequence_vtable;
    var_t4 = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) *arg1;
    do {
        temp_t7 = var_t4 * 4;
        temp_t6 = (u8 *)arg1 + temp_t7;
        var_t4 += 1;
        M2C_FIELD((arg0 + temp_t7), s32 *, 0x48) = (s32) M2C_FIELD(temp_t6, s32 *, 4);
    } while (var_t4 < 0x20U);
}
