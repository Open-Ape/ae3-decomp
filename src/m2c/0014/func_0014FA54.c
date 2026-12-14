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
extern void func_0014D800(int);
extern void _ZdlPv(void *);
extern void func_0014E220(void);
extern void func_001501CC(void);
extern s8 *func_0012FB3C(void *);
extern void func_0038BC28(MenuManager *, int, s128);

extern char D_00699D38[];
extern void *D_006A59F8;
extern void *D_006A5AAC;
extern CinemaName D_006CB8A0, D_006CB8C0, D_006CB8E0, D_006CB900, D_006CB920;
extern char D_006CB940[], D_006CB608[], D_006CB618[];
extern int D_00731130, D_0073112C;
extern u8 D_0073116C;
extern int D_00731170;
extern CinemaChoice *D_00731174;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

void func_0014FA54(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731170 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006CB8A0, sizeof(*key));
        func_0038B5C0(m, D_00731170, D_006CB608, D_006CB940, key);
        func_0038B954(m, D_00731170, 1);
        func_0038BC28(m, D_00731170, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00731174 = item;
        func_0038C7B4(item, 6, 1, 0);
        func_0038CB18(D_00731174, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00731174, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006CB618, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_0073116C = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == (void *)5) {
            name = D_006CB8C0;
            func_00362178(&name);
            D_0073116C = 1;
            if (func_0038CC8C(D_00731174)) {
                D_00731130 = D_0073112C;
                func_0038B048(m, D_00731170);
                func_0013296C(cinema(), func_0014E220);
            } else {
                D_00731130 = D_0073112C;
                func_0038B048(m, D_00731170);
                func_0013296C(cinema(), func_001501CC);
                func_0012FB3C(D_006A5AAC)[0x84] = 1;
            }
        } else if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_00731174, 1, 0.2f);
            name = D_006CB8E0;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_00731174, 0, 0.2f);
            name = D_006CB900;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_00731174, 1, 0.2f);
            name = D_006CB920;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00731174);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(D_0073112C);
        func_0038CC98(D_00731174);
        if (D_0073116C) {
            CinemaChoice *item = D_00731174;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
