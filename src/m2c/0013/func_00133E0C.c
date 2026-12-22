#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct { s128 name[2]; } CinemaName;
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
extern void *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5BA0;
extern CinemaName D_006C8A70;
extern int D_007303E8, D_007303F0, D_00730450, D_00730470, D_00730474;
extern s128 D_00730460;
extern u8 D_006326B0, D_007304B4;

void func_001317A4(void *, int);
void func_001329F4(CinemaState *, int);
void func_0026CD6C(float);
void func_00288498(int, int, int);
int *func_001524C0(void *, int);
void func_0011587C(void *, int);
int func_001159A4(void *, int);
void func_001177C8(void *, int, int, u8);
void func_0011783C(void *, int);
void func_00117A28(void *, int, s128);
void func_00117A68(void *, int, s128);
void func_00117B8C(void *, int, CinemaName *, float);
void func_00133C08(void);
void func_00133D8C(int);
void func_00134098(void);
void func_0013296C(CinemaState *, void (*)(void));

static inline void set_clock(int frame) {
    CinemaClock *clock = D_006A59F8;
    clock->frame = frame;
    clock->seconds = (frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    clock->frame_f = frame;
#endif
}

void func_00133E0C(void) {
    CinemaName name;
    if (start(cinema())) {
        int id;
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_00288498(16, 16, 0);
        func_0026CD6C(0.3f);
        {
            void *list = D_006A5BA0;

            D_00730450 = 0;
            D_00730470 = func_001524C0(list, 4)[9];
        }
        D_007303E8 = 0;
        D_007303F0 = 0;
        func_0011587C(D_006A5AA0, D_00730470);
        D_00730460 = m2c_ee_vec4_bits(0, 0, 50.0f, 0);
        id = func_001159A4(D_006A5AA0, 0);
        func_001177C8(D_006A5AA4, D_00730474 = id, 0x16F, 1);
        func_0011783C(D_006A5AA4, D_00730474);
        {
            s128 v = D_00730460;

            /* matching device: the "m" operand is one more reference of %hi(D_006A5AA4), which gives it s2 */
            __asm__ ("" : "+r"(v) : "m"(D_006A5AA4));
            func_00117A28(D_006A5AA4, D_00730474, v);
        }
        func_00117A68(D_006A5AA4, D_00730474, m2c_ee_vec4_bits(0, 0, -1.0f, 0));
        name = D_006C8A70;
        func_00117B8C(D_006A5AA4, D_00730474, &name, 1.0f);
        set_clock(0);
        func_00133C08();
        D_006326B0 = 0;
        D_007304B4 = 0;
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(0);
        func_0013296C(cinema(), func_00134098);
    }
}
