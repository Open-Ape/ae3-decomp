#include "cinema_state.h"

typedef struct Panel Panel;
typedef struct { s128 name[2]; } CinemaName;
typedef struct {
    u8 pad[4]; f32 f4; u8 pad8[8]; int f10; u8 pad14[4];
#ifndef VERSION_SCPS_15096
    f32 f18;
#endif
} Camera;

void func_0013296C(CinemaState *, void (*)(void));
void *func_00497C90(int);
void func_00125F60(void *, int, void *, int, float);
void func_00125E90(void *, int);
void func_00125EC8(void *);
int func_0038AA78(void *, int);
int func_00499F10(Panel *);
void func_00499C14(Panel *, int);
void func_0049A00C(Panel *);
void func_0049A2FC(Panel *, float);
void func_0013273C(void *, float, float, float);
void func_00362178(CinemaName *);
void func_0014D800(int);
void func_0014EEA4(void);
void func_0014E220(void);

extern char D_00699D38[], D_006CB618[];
extern CinemaName D_006CB700, D_006CB720, D_006CB740;
extern Camera *D_006A59F8;
extern Panel *D_00731128;
extern int D_00731124;
extern int D_0073112C;

void func_0014EB28(void)
{
    CinemaName name;
    if (start(cinema())) {
        /* matching device: split both s1 lifetimes before starting the panel. */
        release_state_register();
        release_state_register();
        func_00125F60(func_00497C90(0), 0, D_006CB618, 0, -1.0f);
        func_00125E90(func_00497C90(0), 7);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_0038AA78(D_00699D38, 0) == 5) {
            int r = func_00499F10(D_00731128);
            D_00731124 = r;
            if (r) {
                name = D_006CB700;
                func_00362178(&name);
                func_0013296C(cinema(), func_0014EEA4);
            } else {
                name = D_006CB720;
                func_00362178(&name);
            }
        } else if (func_0038AA78(D_00699D38, 0) == 6) {
            name = D_006CB740;
            func_00362178(&name);
            func_00499C14(D_00731128, 1);
            func_0013296C(cinema(), func_0014E220);
        } else if (func_0038AA78(D_00699D38, 0) == 10) {
            func_00125EC8(func_00497C90(0));
        } else {
            func_0049A00C(D_00731128);
        }

    }
    if (in_phase(cinema(), 2)) {
        f32 zero = 0.0f;
        func_0013273C(D_006A59F8, zero, zero, 1.0f);
        if (D_00731128)
            func_0049A2FC(D_00731128, zero);
    }

    if (in_phase(cinema(), 3)) {
        Camera *cam;
        int v;
        func_0014D800(D_0073112C);
        v = D_0073112C;
        cam = D_006A59F8;
        cam->f10 = v;
#ifndef VERSION_SCPS_15096
        cam->f18 = v;
#endif
        cam->f4 = (v + 1) * (1.0f / 60.0f);
    }
}
