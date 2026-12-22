#include "cinema_state.h"

/* Camera layout inferred from the frame and time stores. */
typedef struct { s128 words[2]; } CinemaName;
typedef struct {
    u8 pad[4]; f32 seconds; u8 pad8[8]; int frame; u8 pad14[4];
#ifndef VERSION_SCPS_15096
    f32 frameF;
#endif
} Camera;

void func_0013296C(CinemaState *, void (*)(void));
void *func_00497C90(int);
void func_00125F60(void *, int, void *, int, float);
void func_00125E90(void *, int);
void func_00125EC8(void *);
int func_00124FCC(void *);
int func_00125078(void *);
int func_0038AA78(void *, int);
void func_0013273C(void *, float, float, float);
s32 func_00362178(const CinemaName *);
void func_0014D800(int);
void func_0014E8F0(void);
void func_001501CC(void);

extern char D_00699D38[], D_006CB6D0[];
extern CinemaName D_006CB690, D_006CB6B0;
extern Camera *D_006A59F8;
extern int D_0073112C, D_00731130;

void func_0014E564(void)
{
    CinemaName name;
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 1, D_006CB6D0, 0, -2.0f);
        func_00125E90(func_00497C90(0), 4);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *input = D_00699D38;
        void *pad = func_00497C90(0);
        int back = func_00124FCC(pad);
        int forward = func_00125078(func_00497C90(0));
        if (func_0038AA78(input, 0) == 5) {
            name = D_006CB690;
            func_00362178(&name);
            func_0013296C(cinema(), func_0014E8F0);
        } else if (func_0038AA78(input, 0) == 6) {
            name = D_006CB6B0;
            func_00362178(&name);
            func_0013296C(cinema(), func_001501CC);
        } else if (func_0038AA78(input, 0) == 10) {
            func_00125EC8(func_00497C90(0));
        } else if (back > 0) {
            D_0073112C -= back;
            if (D_0073112C <= D_00731130)
                D_0073112C = D_00731130;
        } else if (forward > 0) {
            D_0073112C += forward;
            if (D_0073112C >= 0x383)
                D_0073112C = 0x383;
        }
    }
    if (in_phase(cinema(), 2))
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        int frame;
        Camera *cam;
        func_0014D800(D_0073112C);
        frame = D_0073112C;
        cam = D_006A59F8;
        cam->frame = frame;
#ifndef VERSION_SCPS_15096
        cam->frameF = frame;
#endif
        cam->seconds = (frame + 1) * (1.0f / 60.0f);
    }
}
