#include "cinema_state.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    u8 pad[0x48];
    s32 begin, index;
    u8 rest[0x10];
} Panel;

extern Panel *D_0072F1F4;
extern u8 D_0072F1F8, D_0072F1F9;
extern void *D_006A5AA8, *D_006A5AAC;
extern Name D_006C67E0, D_006C6800, D_006C6820;
extern char D_00699D38[], D_006C6840[];
extern void func_001317A4(void *, u8);
extern void func_001329F4(CinemaState *, int);
extern void func_0026CD6C(float);
extern void func_0012396C(Panel *);
extern void func_00123984(Panel *, int, int);
extern void func_0012389C(void *);
extern void func_001238A4(void *);
extern s32 **func_00497C90(int);
extern s32 **func_00498AB8(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_00125EC8(void *);
extern void *func_0038AA78(void *, int);
extern int func_00362178(Name *);
extern int func_00124768(Panel *);
extern void func_0012FB34(void *, int);
extern s32 func_0012FB3C(void *);
extern void func_00124AA0(Panel *);
extern void func_00124A88(Panel *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00129DE0(void);
extern void func_00129B78(void);

void func_00129784(void)
{
    Name name;
    int on = 1;
    if (start(cinema())) {
        Panel *panel;
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_0026CD6C(0.3f);
        panel = _Znwj(sizeof(Panel));
        func_0012396C(panel);
        D_0072F1F4 = panel;
        func_00123984(panel, 0, 15);
        D_0072F1F9 = 0;
        D_0072F1F8 = 0;
        func_0012389C(func_00498AB8(0));
        func_00125F60(func_00497C90(0), 2, D_006C6840, 0, -1.0f);
        func_00125E90(func_00497C90(0), 4);
    }
    /* matching device: keep the saved camera register */
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        /* matching device: release the state address inside the active phase. */
        release_state_register();
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == (void *)10) {
            func_00125EC8(func_00497C90(0));
        } else if (func_0038AA78(pad, 0) == (void *)6) {
            name = D_006C67E0;
            func_00362178(&name);
            D_0072F1F8 = ((int)on != 0);
            D_0072F1F9 = ((int)on != 0);
        } else if (func_00124768(D_0072F1F4)) {
            /* matching device: separate the panel load from the index calculation. */
            register Panel *selected asm("t7") = D_0072F1F4;
            func_0012FB34(D_006A5AAC, selected->begin + selected->index);
            if (((s8 *)func_0012FB3C(D_006A5AAC))[0x6F] == 4) {
                name = D_006C6800;
                func_00362178(&name);
            } else {
                name = D_006C6820;
                func_00362178(&name);
                D_0072F1F9 = ((int)on != 0);
            }
        }
    }
    if (in_phase(cinema(), 2))
        func_00124AA0(D_0072F1F4);
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        func_00124A88(D_0072F1F4);
        if (D_0072F1F9) {
            func_0012FB34(D_006A5AAC, D_0072F1F4->begin + D_0072F1F4->index);
            if (D_0072F1F8)
                func_0013296C(cinema(), func_00129DE0);
            else
                func_0013296C(cinema(), func_00129B78);
        }
    }
}
