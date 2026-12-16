#include "cinema_state.h"

typedef struct Panel Panel;
typedef struct { u8 pad[0x10]; void *f10; } Camera;

void func_0013296C(CinemaState *, void (*)(void));
void func_0026CCF0(float);
s32 **func_00497C90(int);
void func_00125E90(void *, int);
void func_001169DC(void *, int, void *);
void func_0013FFC8(void *);
void func_00118674(void *, int);
void func_001179A8(void *, int);
void func_00154760(void *);
void func_00498F88(Panel *);
void _ZdlPv(void *);
void func_00288530(int);
void func_0012E614(void);

extern Camera *D_006A59F8;
extern void *D_006A5AA4, *D_006A5BA0;
extern int D_00730970, D_007307C4;
extern Panel *D_007308B0;

void func_00146114(void)
{
    if (start(cinema())) {
        release_state_register();
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_00730970 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        Panel *panel;
        void *cast = D_006A5AA4;
        void *frame = D_006A59F8->f10;
        /* matching device: load the frame before the slot. */
        __asm__("" : "+r"(frame) : "r"(cast));
        func_001169DC(cast, D_007307C4, frame);
        func_0013FFC8(D_006A59F8->f10);
        if (D_00730970++ < 20) return;
        func_00118674(D_006A5AA4, 0);
        func_00118674(D_006A5AA4, 1);
        func_00118674(D_006A5AA4, 2);
        func_00118674(D_006A5AA4, 3);
        func_001179A8(D_006A5AA4, 0);
        func_001179A8(D_006A5AA4, 1);
        func_001179A8(D_006A5AA4, 2);
        func_001179A8(D_006A5AA4, 3);
        func_00154760(D_006A5BA0);
        panel = D_007308B0;
        if (panel) {
            func_00498F88(panel);
            _ZdlPv(panel);
        }
        D_007308B0 = 0;
        func_00288530(16);
        func_0013296C(cinema(), func_0012E614);
    }
}
