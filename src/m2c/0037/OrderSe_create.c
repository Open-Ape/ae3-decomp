#include "common.h"
#include "m2c_macros.h"

void *operator_new();
M2C_UNK OrderTarget_construct();
extern M2C_UNK OrderSe_vtable;
extern M2C_UNK Order_vtable;

/* Makes the order that plays a sound effect, with its name, the object it comes from and the volume. */
void *OrderSe_create(void *arg0, void *arg1, f32 fparg0) {
    void *temp_v0;

    temp_v0 = operator_new(0xA0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &Order_vtable;
    OrderTarget_construct(temp_v0 + 0x10);
    M2C_FIELD(temp_v0, f32 *, 0x90) = fparg0;
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &OrderSe_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
