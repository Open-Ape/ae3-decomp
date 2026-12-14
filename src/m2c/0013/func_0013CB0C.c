#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern int func_0038CC8C(CinemaChoice *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void _ZdlPv(void *);
extern void func_0013794C(void);
extern void func_001367A4(void);
extern void func_0013AEB0(void);
extern void func_00117AC8(void *, int, int);
extern void func_0026CCF0(float);
extern int func_0026CC60(void);
extern void func_0038BC28(MenuManager *, int, s128);

extern void *D_006A59F8;
extern void *D_006A5AAC;
extern u8 D_006326B0;
extern CinemaName D_006C97B0, D_006C97D0;
extern char D_006C97F0[], D_006C95B0[], D_006C95C0[];
extern s16 D_007306AA;
extern int D_0073071C;
extern int func_001256E0(void *);
extern s8 *func_0012FB3C(void *);
extern void func_0013D324(void);
extern void func_0013CE18(void);
extern void func_0013B238(int);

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

void func_0013CB0C(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_0073071C = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006C97B0, sizeof(*key));
        func_0038B5C0(m, D_0073071C, D_006C95B0, D_006C97F0, key);
        func_0038BC28(m, D_0073071C, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        func_00125F60(func_00497C90(0), 0, D_006C95C0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            name = D_006C97D0;
            func_00362178(&name);
            func_0038B048(m, D_0073071C);
            if (D_007306AA >= 899) {
                func_0013296C(cinema(), func_0013D324);
            } else {
                func_0013296C(cinema(), func_0013CE18);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        func_0013B238(D_007306AA);
    }
}
