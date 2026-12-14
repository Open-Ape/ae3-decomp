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
extern void func_0014F6D8(void);
extern void func_0014E8F0(void);
extern void func_00131B8C(void *, int, int);
extern void func_0038BC28(MenuManager *, int, s128);

extern char D_00699D38[];
extern void *D_006A59F8;
extern void *D_006A5AA8;
extern CinemaName D_006CB780, D_006CB7A0, D_006CB7C0, D_006CB7E0, D_006CB800;
extern char D_006CB820[], D_006CB608[], D_006CB618[];
extern int D_00731124, D_0073112C;
extern u8 D_0073115C;
extern int D_00731160;
extern CinemaChoice *D_00731164;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0014F1F0(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731160 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006CB780, sizeof(*key));
        func_0038B5C0(m, D_00731160, D_006CB608, D_006CB820, key);
        func_0038B954(m, D_00731160, 1);
        func_0038BC28(m, D_00731160, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00731164 = item;
        func_0038C7B4(item, 6, 1, 0);
        func_0038CB18(D_00731164, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00731164, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006CB618, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_0073115C = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == (void *)5) {
            D_0073115C = 1;
            func_0038B048(m, D_00731160);
            if (func_0038CC8C(D_00731164)) {
                name = D_006CB7A0;
                func_00362178(&name);
                func_00131B8C(D_006A5AA8, D_0073112C, D_00731124);
                func_0013296C(cinema(), func_0014F6D8);
            } else {
                func_0013296C(cinema(), func_0014E8F0);
            }
        } else if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_00731164, 1, 0.2f);
            name = D_006CB7C0;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_00731164, 0, 0.2f);
            name = D_006CB7E0;
            func_00362178(&name);
        } else if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_00731164, 1, 0.2f);
            name = D_006CB800;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00731164);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(D_0073112C);
        func_0038CC98(D_00731164);
        if (D_0073115C) {
            CinemaChoice *item = D_00731164;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
