#include "common.h"
#include "m2c_macros.h"

int func_0032D214(void);
void Timer_advance(f32 *, f32);
s32 func_00385310(s32);
void func_00385368(s32 *, s32);
extern f32 D_0070C5B8;
extern s128 D_0071B280;

/* State and virtual slots inferred from the switch and indirect calls. */
#define TARGET(p) M2C_FIELD(M2C_FIELD(p, void **, 0x14), void **, 0x14)
#define LOOKUP(p) M2C_FIELD(*(p), void **(**)(void **, s128), 8)(p, D_0071B280)

void State_stg_sts_onUpdate(void *self)
{
    /* matching device: keep the state in s1 across the calls. */
    register s32 state asm("s1") = M2C_FIELD(self, s32 *, 0x44);
    void **manager;
    void **item;
    f32 value;
    void *target;

    switch (state) {
    case 0:
        if (func_00385310((s32)TARGET(self) + 0x10) == 0) {
            Timer_advance(TARGET(self) + 0x650, 1.0f);
            if (M2C_FIELD(self, u8 *, 0x40)) {
                manager = (void **)func_0032D214();
                if (manager) {
                    item = LOOKUP(manager);
                    if (item)
                        M2C_FIELD(*item, void (**)(void **), 8)(item);
                }
                M2C_FIELD(self, s32 *, 0x44) = 1;
            }
        } else {
            M2C_FIELD(self, s32 *, 0x44) = 2;
        }
        return;
    case 2:
        M2C_FIELD(self, s32 *, 0x44) = 3;
        break;
    case 1:
        manager = (void **)func_0032D214();
        if (manager && (item = LOOKUP(manager))) {
            value = M2C_FIELD(item, f32 *, 4);
            if (value > 0.0f) {
                func_00385368(TARGET(self) + 0x10, 1);
                target = TARGET(self);
                M2C_FIELD(target, s8 *, 0x605) = state;
                M2C_FIELD(target, s8 *, 0x5F4) = state;
            }
            if (value == -1.0f)
                M2C_FIELD(self, s32 *, 0x44) = 0;
            else if (value != D_0070C5B8)
                Timer_advance(TARGET(self) + 0x650, value * 3.0f);
            else
                M2C_FIELD(self, s32 *, 0x44) = 2;
        } else {
            M2C_FIELD(self, s32 *, 0x44) = 0;
        }
        break;
    }
}
