#include "cinema_state.h"

typedef struct Panel Panel;

extern void *func_00497C90(int);
extern void *func_00498AB8(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_0026CCF0(f32);
extern int func_0026CC60(void);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0012397C();
extern u8 func_0012395C(void *);
extern void func_00124AA0(Panel *);
extern void func_001238A4(void *);
extern void func_00123D54(Panel *);
extern s8 *func_0012FB3C(void *);
extern void _ZdlPv(void *);
extern void func_00129FC4(void);
extern void func_0012A410(void);
extern void func_0012A560(void);

extern void *D_006A5AAC;
extern char D_006C6860[];
extern Panel *D_0072F1F4;

void func_00129B78(void) {
    if (start(cinema())) {
        func_0026CCF0(0.2f);
    release_state_register();
    preserve_camera_register();
        func_00125F60(func_00497C90(0), 0, D_006C6860, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    if (in_phase(cinema(), 2)) {
        func_00124AA0(D_0072F1F4);
    }
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        if (!func_0026CC60()) {
            Panel *panel;
            if (!func_0012FB3C(D_006A5AAC)[0x6F]) {
                func_0013296C(cinema(), func_00129FC4);
            } else if (func_0012395C(func_00498AB8(0))) {
                func_0013296C(cinema(), func_0012A410);
            } else {
                func_0013296C(cinema(), func_0012A560);
            }
            func_00498AB8(1);
            func_00123D54(D_0072F1F4);
            panel = D_0072F1F4;
            if (panel) {
                func_0012397C(panel);
                _ZdlPv(panel);
            }
        }
    }
}
