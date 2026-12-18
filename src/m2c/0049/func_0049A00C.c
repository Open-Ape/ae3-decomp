#include "common.h"
#include "m2c_macros.h"
void func_00131BAC();
s32 func_00362178();
void *func_0038AA78(void *, s32);
s32 func_0038E4BC();
void func_0038F028(s32, s32, f32);
void func_00499C14();
s32 func_00499F10();
extern s32 D_006496FC;
extern M2C_UNK D_00699D38;
extern s32 D_006A5AA8;
typedef struct { s128 a,b; } Name;
extern Name D_006CBAA0;
extern Name D_006CBAC0;
extern Name D_006CBAE0;
extern Name D_006CBB00;
extern Name D_006CBB20;
extern Name D_006CBB40;
extern M2C_UNK D_006CBB60;
extern M2C_UNK D_006CBB70;

void func_0049A00C(void *arg0) {
    void *pad = &D_00699D38;
    Name key;
    f32 frame;

    s32 temp_s0;
    s32 row;
    s32 column;
    s32 temp_t6;
    s32 mode;
    s32 temp_t7;
    s32 action;
    s32 limit;

    /* matching device: put the first pad argument in a0. */
    register void *first asm("a0") = pad;
    /* matching device: load the direction after forming the pad address. */
    __asm__("" : "+r"(first));
    if ((s32)func_0038AA78(first, 0) == 3) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_t6 != 1) {
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
            M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t6 - 1);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            func_00499C14(arg0, 0);
            key = D_006CBAA0;
            func_00362178(&key);
        }
    } else if ((s32)func_0038AA78(pad, 0) == 4) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_t7 != 3) {
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
            M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t7 + 1);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            func_00499C14(arg0, 0);
            key = D_006CBAC0;
            func_00362178(&key);
        }
    } else if ((s32)func_0038AA78(pad, 4) == 1) {
        if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0x14) != 0) {
                key = D_006CBAE0;
                func_00362178(&key);
                M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) - 1);
                func_00499C14(arg0, 0);
            }
        } else {
            key = D_006CBB00;
            func_00362178(&key);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 1);
        }
    } else {
        action = (s32)func_0038AA78(pad, 4);
        if (action == 2) {
            mode = M2C_FIELD(arg0, s32 *, 8);
            limit = 0;
            switch (mode) {
            case 1:
                /* matching device: retain the first case before fallthrough. */
                while (0) {}
            case 2: limit = 15; break;
            case 3: limit = 30; break;
            }
            column = M2C_FIELD(arg0, s32 *, 0x10);
            if (column >= 7) {
                row = M2C_FIELD(arg0, s32 *, 0x14);
                if ((row + column) >= (limit - 1)) {
                    M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((limit - column) - 1);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (row + 1);
                    func_00499C14(arg0, 0);
                    key = D_006CBB20;
                    func_00362178(&key);
                }
            } else if (column >= limit) {
                M2C_FIELD(arg0, s32 *, 0x10) = limit;
            } else {
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (column + 1);
                key = D_006CBB40;
                func_00362178(&key);
            }
        }
    }
    func_0038F028(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB60), M2C_FIELD(arg0, f32 *, 0xC));
    func_0038F028(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB70), M2C_FIELD(arg0, f32 *, 0xC));
    frame = M2C_FIELD(arg0, f32 *, 0xC);
    if (frame >= 24.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (frame + 1.0f);
    }
    if (D_006496FC & 2) {
        temp_s0 = D_006A5AA8;
        func_00131BAC(temp_s0, func_00499F10(arg0));
    }
}
