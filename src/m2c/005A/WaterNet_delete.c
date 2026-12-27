#include "common.h"
#include "m2c_macros.h"

M2C_UNK Gadget_destruct_base();
M2C_UNK operator_delete();
extern s32 D_00697220;
extern M2C_UNK WaterNet_vtable;

/* Destroys the water net and frees its memory, when the clothes are deleted. */
void WaterNet_delete(M2C_UNK **arg0) {
    *arg0 = &WaterNet_vtable;
    D_00697220 = 0;
    Gadget_destruct_base(arg0);
    operator_delete(arg0);
}
