#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void *func_00497C90(int);
extern void func_00125E90(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern int func_0026CC60(void);
extern void func_0038BC28(MenuManager *, int, s128);

extern void *D_006A5AAC;
extern u8 D_006326B0;
extern CinemaName D_006CB960, D_006CB980;
extern char D_006CB9A0[], D_006CB608[];
extern int D_00731178;
extern int func_001256E0(void *);
extern s8 *func_0012FB3C(void *);
extern void func_001501CC(void);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline u8 skipped(void) {
    if (D_006326B0) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_0014FF60(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00731178 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006CB960, sizeof(*key));
        func_0038B5C0(m, D_00731178, D_006CB608, D_006CB9A0, key);
        func_0038BC28(m, D_00731178, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        func_00125E90(func_00497C90(0), 1);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            name = D_006CB980;
            func_00362178(&name);
            func_0038B048(m, D_00731178);
            func_0013296C(cinema(), func_001501CC);
            func_0012FB3C(D_006A5AAC)[0x84] = 1;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
}
