#include "common.h"
#include "m2c_macros.h"

void **func_0027CDB0(s32, const void *);
void ***func_00281870(void);
s32 func_00281994(void ****);
extern u8 *D_00649690;

s32 script_pop_all_lights(void) {
    u8 *begin;
    s32 offset;
    s32 id;
    u32 index;
    void *table;
    void *result;

    index = 0;
    id = func_00281994((void ****)func_00281870());
    table = D_00649690 + 8;
    /* matching device: constrain the lifetime of table. */
    __asm__("" : "+r"(table));
    goto test;
visit:
    {
        offset = index * 0x30;
        index += 1;
        result = func_0027CDB0(id, begin + offset);
        if (result != NULL) {
            M2C_FIELD(result, u8 *, 0x40) = (u8) M2C_FIELD((M2C_FIELD(table, u8 **, 0) + offset), u8 *, 0x20);
        }
    }
test:
    begin = M2C_FIELD(table, u8 **, 0);
    /* Divide the aligned byte difference by the 0x30-byte stride. */
    if (index < (u32) (((s32) (M2C_FIELD(table, u8 **, 4) - begin) >> 4) * 0xAAAAAAAB))
        goto visit;
    return 0;
}
