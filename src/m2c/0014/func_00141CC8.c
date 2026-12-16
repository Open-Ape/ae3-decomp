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
extern u8 D_007308FC;
extern float D_00730900;
extern char D_006C9F80[];
extern s32 **func_00497C90(int);
extern void func_00125E90(void *, int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00499344(CinemaDial *);
extern void func_0013FA78(int);
extern void func_00142038(void);

void func_00141CC8(void)
{
    if (start(cinema())) {
        CinemaDial *d = D_007308B0;
        D_007308FC = 0;
        d->field30 = 0;
        d->field54 = 0;
        d->field34 = 0;
        d->field58 = 0;
        d->field5C = 0;
        d->field60 = 0;
        d->field38 = 0;
        D_00730900 = 1.0f;
        if (D_007308A0 <= 0.0f) {
            func_00125E90(func_00497C90(0), 4);
        } else {
            func_00125E90(func_00497C90(0), 6);
        }
        func_00125F60(func_00497C90(0), 1, D_006C9F80, 0, -2.0f);
    }
    /* matching device: control the saved state address lifetime */
    preserve_camera_register();
    /* matching device: control the saved state address lifetime */
    release_state_register();
    if (in_phase(cinema(), 0)) {
        if (!D_00632748) {
            if (D_00730900 <= 0.001f) {
                D_00730900 = 0.0f;
                D_007308FC = 1;
            } else {
                D_00730900 *= 0.82f;
            }
        }
    }
    if (in_phase(cinema(), 1)) {
        if (D_00632748) return;
        func_00499344(D_007308B0);
        func_0013FA78(1);
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_00499630(D_007308B0, D_00730900);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        } else if (D_007308FC) {
            func_0013296C(cinema(), func_00142038);
        }
    }
}
