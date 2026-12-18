#include "common.h"
#include "m2c_macros.h"

void func_00203154(s32);
void func_0020383C(void);
void func_002038A8(void);
void func_00203A74(void);
void func_00203B60(void);
void func_00203C48(void);
void func_00203D10(void);
void func_00203D90(void);
s32 func_00346A14(s32, s32);
s32 func_0036900C(void **);
_Bool func_0036A340(void *, const char *);

extern void **D_006981D0;
extern void *D_006981D8;
extern const char D_007116A8[];

void func_0034683C(void *self)
{
    u32 state;
    s32 request;
    s32 apply;
    s32 target;

    request = M2C_FIELD(self, s32 *, 0x414);
    if (!request)
        return;

    apply = 0;
    if (((u32)request - 2) < 3U) {
        state = M2C_FIELD(self, s32 *, 0x410);

        if (state != 0xB) {
            if (state == 2) {
                if (func_0036900C(D_006981D0) != 0) {
                    func_0020383C();
                    target = 9;
                    goto set_state;
                }
            } else if (state == 9) {
                u32 range = (u32)request - 3;

                if (range < 2U) {
                    target = 3;
                    /* matching device: keep the assignment in the branch delay slot. */
                    __asm__("");
                    goto set_state;
                }
            } else if (state == 3) {
                if (func_0036A340(D_006981D8, D_007116A8) != 0) {
                    func_00203154(M2C_FIELD(self, s32 *, 0x418));
                    target = 0xA;
set_state:
                    M2C_FIELD(self, s32 *, 0x410) = target;
                }
            } else if (state == 0xA) {
                if (request == 4) {
                    M2C_FIELD(self, s32 *, 0x410) = request;
                }
            } else if (state == 4) {
                if (func_0036A340(D_006981D8, D_007116A8) != 0) {
                    func_00203A74();
                    M2C_FIELD(self, s32 *, 0x410) = 0xB;
                }
            } else if (func_00346A14((s32)self, M2C_FIELD(self, s32 *, 0x418)) != 0) {
                M2C_FIELD(self, s32 *, 0x410) = 2;
            }
        }
    } else if (M2C_FIELD(self, s32 *, 0x410) != request) {
        if (request == 1) {
            apply = 1;
            func_002038A8();
        } else if (request == 5) {
            apply = 1;
            func_00203B60();
        } else if (request == 6) {
            apply = 1;
            func_00203C48();
        } else if (request == 7) {
            apply = 1;
            func_00203D10();
        } else if (request == 8) {
            apply = 1;
            func_00203D90();
        }
    }
    if (apply != 0) {
        s32 next = M2C_FIELD(self, s32 *, 0x414);
        M2C_FIELD(self, s32 *, 0x414) = 0;
        M2C_FIELD(self, s32 *, 0x410) = next;
    }
}
