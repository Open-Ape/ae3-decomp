#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E1728();                            /* extern */
M2C_UNK **func_0041B800();                   /* extern */
void func_004C6B5C(void *, void *);          /* extern */
void func_004C6B6C(void *);                      /* extern */
extern M2C_UNK **D_0063F8EC;

void func_001E1180(void) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x24);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    func_004C6B5C((u8 *)temp_v0 + 0xC, sp);
    func_004C6B6C(sp);
    func_004C6B5C((u8 *)temp_v0 + 0x18, sp);
    func_004C6B6C(sp);
    D_0063F8EC = temp_v0;
    func_001E1728();
}
