#include "common.h"
#include "m2c_macros.h"
void func_002BD378();
void func_002C5F7C();
void func_002C6108();
extern void *D_00693B1C;
typedef struct { s128 a, b; } KeyCopy;
extern const KeyCopy D_006FB340;
extern const KeyCopy D_006FB360;

void func_00548674(void) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_t7;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = D_00693B1C;
    if (temp_s0 != NULL) {
        temp_s1 = temp_s0 + 0x60;
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x2E0);
        if (!(temp_t7 & 0x20000000)) {
            M2C_FIELD(temp_s0, s32 *, 0x2E0) = (s32) (temp_t7 | 0x20000000);
            M2C_FIELD(temp_s0, s32 *, 0x2E8) = 2;
            M2C_FIELD(temp_s0, s32 *, 0x29C) = 0;
            func_002C6108(temp_s1);
            *(KeyCopy *)sp = D_006FB340;
            func_002C5F7C(temp_s1, sp);
            *(KeyCopy *)sp = D_006FB360;
            func_002BD378(sp, 2);
            M2C_FIELD(temp_s0, s32 *, 0x2F4) = 0;
        }
    }
}
