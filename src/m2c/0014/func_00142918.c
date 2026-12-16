#include "cinema_state.h"

extern u8 D_00632748;
extern void *D_006A59F8;
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern int func_0026CC60(void);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013FEA0(void);

static inline u8 skipped(void)
{
    if (D_00632748)
        return func_0026CC60() ^ 1;
    return 0;
}

typedef struct {
    u8 pad[0x30];
    int field30, field34, field38;
    u8 pad3C[0x18];
    int field54, field58, field5C, field60;
} CinemaDial;

extern CinemaDial *D_007308B0;
extern void func_00499630(CinemaDial *, float);
extern int D_007308A0;
extern u8 D_00730904, D_00730905;
extern f32 D_00730908;
extern void func_00141210(void);
extern void func_00142C70(void);
extern void func_00144304(void);

void func_00142918(void)
{
    if (start(cinema())) {
        D_00730905 = 0;
        D_00730908 = 0.004f;
    }
    /* matching device: control the saved state address lifetime */
    preserve_camera_register();
    /* matching device: control the saved state address lifetime */
    release_state_register();
    if (in_phase(cinema(), 0)) {
        if (!D_00632748) {
            if (D_00730908 >= 0.999f) {
                D_00730908 = 1.0f;
                D_00730905 = 1;
            } else {
                D_00730908 *= 1.18f;
            }
        }
    }
    if (in_phase(cinema(), 1)) {
        if (D_00632748) return;
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_00499630(D_007308B0, D_00730908);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        } else if (D_00730905) {
            if (D_00730904) {
                func_0013296C(cinema(), func_00141210);
            } else if (!D_007308B0->field30) {
                func_0013296C(cinema(), func_00142C70);
            } else {
                func_0013296C(cinema(), func_00144304);
            }
        }
    }
}
