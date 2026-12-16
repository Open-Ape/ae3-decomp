#include "cinema_state.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    u8 pad[0x48];
    s32 begin, index;
    u8 rest[0x10];
} Panel;

extern Panel *D_0073078C;
extern u8 D_00730790, D_00730791;
extern void *D_006A5AAC;
extern Name D_006C99F0, D_006C9A10;
extern char D_00699D38[], D_006C9A30[];
extern void func_0026CD6C(float);
extern void func_0012396C(Panel *);
extern void func_00123984(Panel *, int, int);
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
extern void func_00124AA0(Panel *);
extern void func_00124A88(Panel *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013F860(void);
extern void func_0013E7F4(void);

extern void func_00123894(void *, int);
extern void func_00123D54(Panel *);
extern void func_0012397C(Panel *);
extern void _ZdlPv(void *);

void func_0013E464(void)
{
    Name name;
    int on = 1;
    if (start(cinema())) {
        Panel *panel;
        func_0026CD6C(0.3f);
        panel = _Znwj(sizeof(Panel));
        func_0012396C(panel);
        D_0073078C = panel;
        func_00123984(panel, 2, 15);
        D_00730791 = 0;
        D_00730790 = 0;
        func_00125F60(func_00497C90(0), 2, D_006C9A30, 0, -1.0f);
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
            name = D_006C99F0;
            func_00362178(&name);
            D_00730790 = ((int)on != 0);
            D_00730791 = ((int)on != 0);
        } else if (func_00124768(D_0073078C)) {
            name = D_006C9A10;
            func_00362178(&name);
            D_00730791 = ((int)on != 0);
        }
    }
    if (in_phase(cinema(), 2))
        func_00124AA0(D_0073078C);
    if (in_phase(cinema(), 3)) {
        /* matching device: switch from the phase pointer to the panel in s1. */
        release_state_register();
        func_001238A4(func_00498AB8(0));
        func_00124A88(D_0073078C);
        if (D_00730791) {
            Panel *panel;
            int index = D_0073078C->begin + D_0073078C->index;
            func_00123894(func_00498AB8(0), index);
            func_0012FB34(D_006A5AAC, D_0073078C->begin + D_0073078C->index);
            func_00123D54(D_0073078C);
            panel = D_0073078C;
            if (panel) {
                func_0012397C(panel);
                _ZdlPv(panel);
            }
            if (D_00730790)
                func_0013296C(cinema(), func_0013F860);
            else
                func_0013296C(cinema(), func_0013E7F4);
        }
    }
}
