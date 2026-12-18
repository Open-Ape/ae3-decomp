#include "common.h"
#include "m2c_macros.h"
s32 func_0025B980(void *);
s8 func_002EF308(void *, f32);
void func_002EFD04(void *, f32);

/* matching device: use the EE single-precision minimum for the step limit. */
static inline f32 ee_min_s(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
void func_002F4788(s32 *self) {
    f32 targetLeft;
    f32 targetRight;
    f32 left;
    f32 right;
    s32 *cursor;
    s32 item;
    s32 mode;
    s32 remaining;
    void *second;
    void *first;

    mode = M2C_FIELD(self, s32 *, 0xD10);
    cursor = self;
    if (mode == 1) {
        func_0025B980(M2C_FIELD(self, void **, 0xCB0));
        func_0025B980(M2C_FIELD(cursor, void **, 0xCB4));
        first = M2C_FIELD(cursor, void **, 0xCB0);
        left = M2C_FIELD(cursor, f32 *, 0x4C4);
        targetLeft = M2C_FIELD(first, f32 *, 0x240);
        if (targetLeft < left) {
            left -= ee_min_s(0.01f, (f32) (left - targetLeft));
        }
        M2C_FIELD(cursor, f32 *, 0x4C4) = left;
        second = M2C_FIELD(cursor, void **, 0xCB4);
        right = M2C_FIELD(cursor, f32 *, 0x4C8);
        M2C_FIELD(cursor, f32 *, 0x4CC) = (f32) M2C_FIELD(first, f32 *, 0x240);
        targetRight = M2C_FIELD(second, f32 *, 0x240);
        if (targetRight < right) {
            right -= ee_min_s(0.01f, (f32) (right - targetRight));
        }
        M2C_FIELD(cursor, f32 *, 0x4C8) = right;
        M2C_FIELD(cursor, f32 *, 0x4D0) = (f32) M2C_FIELD(second, f32 *, 0x240);
    } else if (mode == 2) {
        M2C_FIELD(cursor, s8 *, 0xD1C) = func_002EF308(M2C_FIELD(self, void **, 0xCB0), M2C_FIELD(cursor, f32 *, 0xD14));
        func_002EF308(M2C_FIELD(cursor, void **, 0xCB4), M2C_FIELD(cursor, f32 *, 0xD14));
        M2C_FIELD(cursor, f32 *, 0xD14) = (f32) (M2C_FIELD(cursor, f32 *, 0xD14) + M2C_FIELD(cursor, f32 *, 0xD18));
    } else if (mode == 3) {
        cursor = self + 812;
        /* matching device: constrain the lifetime of cursor. */
        __asm__("" : "+r"(cursor));
        remaining = 1;
        do {
            item = *cursor;
            remaining -= 1;
            cursor++;
            func_002EFD04((void *)item, 1.0f);
        } while (remaining >= 0);
    }
}
