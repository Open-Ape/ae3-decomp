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
extern void func_00126FE4(void);
extern void func_00116860(void *);
extern void func_001150DC(void *);
extern void func_00116260(void *);
extern void func_00131A90(void *);
extern void func_00127E84(void);
extern void func_00128734(void);
extern void func_00128150(void);
extern void func_001285B8(void);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern void *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5AAC, *D_006A5AB0;
extern const float D_006C664C[], D_006C6650[];
extern char D_006C65B0[];
extern Panel *D_0072F1D0;

void func_00127B8C(void) {
    if (start(cinema())) {
        func_0026CCF0(scalar(D_006C664C));
        {
            void *window = func_00497C90(0);
            func_00125F60(window, 0, D_006C65B0, 0, scalar(D_006C6650));
        }
        func_00125E90(func_00497C90(0), 8);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 2)) {
        func_00124AA0(D_0072F1D0);
    }
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        func_00126FE4();
        if (!func_0026CC60()) {
            Panel *panel;
            s8 *p;
            func_00116860(D_006A5AA4);
            func_001150DC(D_006A5AA0);
            func_00116260(D_006A5AB0);
            func_00131A90(D_006A5AA8);
            p = func_0012FB3C(D_006A5AAC);
            if (p[0x6F] >= 10) {
                if (p[3])
                    func_0013296C(cinema(), func_00127E84);
                else
                    func_0013296C(cinema(), func_00128734);
            } else if (p[0x6F] == 0) {
                func_0013296C(cinema(), func_00128150);
            } else if (p[0x6F] == 1) {
                if (func_0012395C(func_00498AB8(0)))
                    func_0013296C(cinema(), func_001285B8);
                else
                    func_0013296C(cinema(), func_00128734);
            } else if (p[0x6F] == 2) {
                func_0013296C(cinema(), func_00128734);
            }
            func_00123D54(D_0072F1D0);
            panel = D_0072F1D0;
            if (panel) {
                func_0012397C(panel);
                _ZdlPv(panel);
            }
        }
    }
}
