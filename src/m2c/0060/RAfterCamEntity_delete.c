#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();
void func_0037D6B8();
M2C_UNK func_0041A3B0();
extern void *Entity_vtable;
extern void *RAfterCamEntity_vtable;

void RAfterCamEntity_delete(void ***arg0) {
    s32 temp_t6;
    void ***temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, void ***, 0) = &RAfterCamEntity_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xFC);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    temp_s0 = M2C_FIELD(arg0, void ****, 0x108);
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        func_0041A3B0(temp_s0);
    }
    func_0037D6B8((u8 *)arg0 + 0x100);
    M2C_FIELD(arg0, void ***, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
