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
extern void func_00131A90(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0014D800(int);
extern void _ZdlPv(void *);
extern void func_0014E220(void);
extern void func_001501CC(void);

extern char D_00699D38[];
extern void *D_006A59F8;
extern void *D_006A5AA8;
extern CinemaName D_006CB550, D_006CB570, D_006CB590, D_006CB5B0, D_006CB5D0;
extern char D_006CB5F0[], D_006CB608[], D_006CB618[];
extern int D_0073113C;
extern u8 D_00731140;
extern CinemaChoice *D_00731144;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0014DD50(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_0073113C = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006CB550, sizeof(*key));
        func_0038B5C0(m, D_0073113C, D_006CB608, D_006CB5F0, key);
        func_0038B954(m, D_0073113C, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00731144 = item;
        func_0038C7B4(D_00731144, 15, 1, 0);
        func_0038CB18(D_00731144, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00731144, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006CB618, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_00731140 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9 && func_0038AA78(pad, 0) == (void *)5) {
            name = D_006CB570;
            func_00362178(&name);
            func_0038B048(m, D_0073113C);
            D_0073113C = -1;
            D_00731140 = 1;
            if (func_0038CC8C(D_00731144)) {
                func_00131A90(D_006A5AA8);
                func_0013296C(cinema(), func_0014E220);
            } else {
                func_0013296C(cinema(), func_001501CC);
            }
        }
        if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_00731144, 1, 0.2f);
            name = D_006CB590;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_00731144, 0, 0.2f);
            name = D_006CB5B0;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_00731144, 1, 0.2f);
            name = D_006CB5D0;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00731144);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(0);
        func_0038CC98(D_00731144);
        if (D_00731140) {
            CinemaChoice *item = D_00731144;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
