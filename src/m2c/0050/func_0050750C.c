#include "common.h"
#include "m2c_macros.h"
void func_002473B8(s128 *, s128, s32);
s128 func_002475AC(s128);
void *func_002475B4();
s32 func_002475E4();
s32 func_0024771C();
extern s32 D_00649300;
extern M2C_UNK D_0073BD90;
extern M2C_UNK D_0073BE30;
extern M2C_UNK D_0073BE70;
extern M2C_UNK D_0073BEB0;
extern M2C_UNK D_0073BF50;


s32 func_0050750C(u8 *self, s32 cursor) {
    /* matching device: align the two matrix copies and their shared work buffer. */
    u8 sp[0x120] __attribute__((aligned(16)));
    void *first;
    void *second;
    s32 next;
    s32 mode;
    s32 result;
    void *params;

    mode = M2C_FIELD(self, s32 *, 0x60);
    if (mode != 0) {
        result = cursor;
        if (mode == 1) {
            func_002473B8((s128 *)sp, func_002475AC(M2C_FIELD(self, s128 *, 0x50)), 0xA);
            M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(self, s128 *, 0x10);
            M2C_FIELD(sp, s128 *, 0xB0) = M2C_FIELD(self, s128 *, 0x20);
            M2C_FIELD(sp, s128 *, 0xC0) = M2C_FIELD(self, s128 *, 0x30);
            M2C_FIELD(sp, s128 *, 0xD0) = M2C_FIELD(self, s128 *, 0x40);
            first = func_002475B4(cursor, D_00649300, &M2C_FIELD(sp, s128 *, 0xA0), 0xA, 0, sp, &D_0073BD90);
            M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(self, s128 *, 0x10);
            M2C_FIELD(sp, s128 *, 0xB0) = M2C_FIELD(self, s128 *, 0x20);
            M2C_FIELD(sp, s128 *, 0xC0) = M2C_FIELD(self, s128 *, 0x30);
            M2C_FIELD(sp, s128 *, 0xD0) = M2C_FIELD(self, s128 *, 0x40);
            second = func_002475B4(first, D_00649300, &M2C_FIELD(sp, s128 *, 0xA0), 4, 0, sp, &D_0073BE30);
            M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(self, s128 *, 0x10);
            M2C_FIELD(sp, s128 *, 0xB0) = M2C_FIELD(self, s128 *, 0x20);
            M2C_FIELD(sp, s128 *, 0xC0) = M2C_FIELD(self, s128 *, 0x30);
            M2C_FIELD(sp, s128 *, 0xD0) = M2C_FIELD(self, s128 *, 0x40);
            cursor = (s32)func_002475B4(second, D_00649300, &M2C_FIELD(sp, s128 *, 0xA0), 4, 0, sp, &D_0073BE70);
            goto done;
        }
    } else {
        params = self + 0x50;
        M2C_FIELD(sp, s128 *, 0xE0) = M2C_FIELD(self, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0xF0) = M2C_FIELD(self, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x100) = M2C_FIELD(self, s128 *, 0x30);
        M2C_FIELD(sp, s128 *, 0x110) = M2C_FIELD(self, s128 *, 0x40);
        next = func_002475E4(cursor, &M2C_FIELD(sp, s128 *, 0xE0), &D_0073BEB0, 0xA, params, 1);
        M2C_FIELD(sp, s128 *, 0xE0) = M2C_FIELD(self, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0xF0) = M2C_FIELD(self, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x100) = M2C_FIELD(self, s128 *, 0x30);
        M2C_FIELD(sp, s128 *, 0x110) = M2C_FIELD(self, s128 *, 0x40);
        cursor = func_0024771C(next, &M2C_FIELD(sp, s128 *, 0xE0), &D_0073BF50, 6, params);
done:
        result = cursor;
    }
    return result;
}
