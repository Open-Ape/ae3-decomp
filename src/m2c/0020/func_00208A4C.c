#include "common.h"
#include "m2c_macros.h"
void *func_0015BA58(s32 *, s32);
void *func_0015BDE0(void);
void func_0015BE30();
void func_0015BE88();
void func_0020897C();
extern f32 D_00635488;
extern u8 D_00647930;
typedef struct { s32 buttons, reserved; f32 stick[4]; } Input;
extern Input D_006496F8;
extern M2C_UNK D_006DFAA8;

void func_00208A4C(f32 *arg0) {
    f32 elapsed;
    void *display;
    s32 idle;

    if (D_00647930 != 0) {
        idle = 0;
        if ((D_006496F8.buttons == 0) && (D_006496F8.stick[0] == 0.0f) &&
            (D_006496F8.stick[1] == 0.0f) && (D_006496F8.stick[2] == 0.0f) &&
            (D_006496F8.stick[3] == 0.0f)) {
            idle = 1;
        }
        if (idle & 0xFF) {
            elapsed = *arg0 + D_00635488;
            *arg0 = elapsed;
            if (elapsed > 180.0f) {
                func_0020897C();
                return;
            }
            display = func_0015BA58(func_0015BDE0(), 2);
            func_0015BE88(display, 0x1B0, 0x190);
            func_0015BE30(display, &D_006DFAA8, (s32) *arg0);
            return;
        }
        *arg0 = 0.0f;
    }
}
