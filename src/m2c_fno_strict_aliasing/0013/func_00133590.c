/* matching device: -Os -G0 -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "cinema_state.h"
#include "m2c_ee_packed.h"

/* Layout and phase names are provisional. */
typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern s32 **func_00497C90(int);
extern int func_001256E0(void *);
extern void func_00125E90(void *, int);
extern void func_0038D9CC(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013395C(void);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

extern CinemaName D_006C8A20;
extern char D_006C89D8[], D_006C8A40[];
/* matching device: constrain load placement for D_00730378. */
extern const int D_00730378;
extern void *D_00730374;
extern int D_007303D8;

void func_00133590(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007303D8 = 0;
        *name = D_006C8A20;
        func_0038B5C0(m, D_00730378, D_006C89D8, D_006C8A40, name);
        func_00125E90(func_00497C90(0), 8);
    }
    if (in_phase(cinema(), 1) && func_001256E0(func_00497C90(0)))
        func_0013296C(cinema(), func_0013395C);
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00730374, 8);
    if (in_phase(cinema(), 3) && D_007303D8++ >= 240)
        func_0013296C(cinema(), func_0013395C);
}
