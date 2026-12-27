/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void OrderTarget_construct();
extern M2C_UNK OrderAnimReplay_vtable;
extern M2C_UNK Order_vtable;

/* Makes the order that plays a motion some times at a given rate, or by a turning handle; the start time only decides
 * whether it begins at the end. */
void *OrderAnimReplay_create(void *arg0, s32 arg1, void *arg2, f32 fparg0, f32 fparg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0xB0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &Order_vtable;
    OrderTarget_construct(temp_v0 + 0x10);
    M2C_FIELD(temp_v0, f32 *, 0xA0) = fparg1;
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, f32 *, 0x94) = fparg0;
    M2C_FIELD(temp_v0, s32 *, 0x90) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &OrderAnimReplay_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    return temp_v0;
}
