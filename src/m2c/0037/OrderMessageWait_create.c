#include "common.h"
#include "m2c_macros.h"

void *operator_new();
M2C_UNK OrderTarget_construct();
extern M2C_UNK OrderMessageWait_vtable;
extern M2C_UNK Order_vtable;

/* Makes the order that waits until an object has received a certain message. */
void *OrderMessageWait_create(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = operator_new(0x90);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &Order_vtable;
    OrderTarget_construct(temp_v0 + 0x10);
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &OrderMessageWait_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    return temp_v0;
}
