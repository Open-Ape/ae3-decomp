#include "cinema_state.h"

/* The clock of the cinema mode. */
typedef struct {
    int unk0;
    f32 seconds;
    int unk8, unkC;
    int frame;
    int unk14;
#ifndef VERSION_SCPS_15096
    f32 frame_f; /* the frame as a float; the Japanese version does not keep it */
#endif
} CinemaClock;

extern CinemaClock *D_006A59F8;
extern void *D_006A5AA8, *D_00731128;
extern int D_0073112C, D_00731130;
void func_001317A4(void *, int);
void func_001329F4(CinemaState *, int);
void func_0026CD6C(float);
void func_00288498(int, int, int);
void func_0014D67C(void);
void func_00499A68(void *);
void func_0014D800(int);
void func_0014DAAC(void);
void func_0013296C(CinemaState *, void (*)(void));

static inline void set_clock(int frame) {
    CinemaClock *clock = D_006A59F8;
    clock->frame = frame;
    clock->seconds = (frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    clock->frame_f = frame;
#endif
}

void func_0014D898(void) {
    if (start(cinema())) {
        void *p;
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        D_0073112C = D_00731130 = 0;
        func_0026CD6C(0.3f);
        func_00288498(15, 16, 0);
        set_clock(0);
        func_0014D67C();
        D_00731128 = 0;
        p = _Znwj(0x38);
        func_00499A68(p);
        D_00731128 = p;
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        func_0014D800(0);
        func_0013296C(cinema(), func_0014DAAC);
    }
}
