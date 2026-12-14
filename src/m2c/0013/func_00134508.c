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
extern void func_00133D8C(void *);
extern void _ZdlPv(void *);
extern void func_001349CC(void);
extern void func_0013AEB0(void);

extern char D_00699D38[];
extern void *D_006A59F8;
extern CinemaName D_006C8AC0, D_006C8AE0, D_006C8B00, D_006C8B20, D_006C8B40;
extern char D_006C8B60[], D_006C8B78[], D_006C8B88[];
extern void *D_00730450;
extern int D_00730508;
extern u8 D_0073050C;
extern CinemaChoice *D_00730510;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_00134508(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730508 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C8AC0, sizeof(*key));
        func_0038B5C0(m, D_00730508, D_006C8B78, D_006C8B60, key);
        func_0038B954(m, D_00730508, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730510 = item;
        func_0038C7B4(D_00730510, 16, 1, 0);
        func_0038CB18(D_00730510, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730510, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_0073050C = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9 && func_0038AA78(pad, 0) == (void *)5) {
            name = D_006C8AE0;
            func_00362178(&name);
            func_0038B048(m, D_00730508);
            D_00730508 = -1;
            D_0073050C = 1;
            if (func_0038CC8C(D_00730510)) {
                func_0013296C(cinema(), func_001349CC);
            } else {
                func_0013296C(cinema(), func_0013AEB0);
            }
        }
        if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_00730510, 1, 0.2f);
            name = D_006C8B00;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_00730510, 0, 0.2f);
            name = D_006C8B20;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_00730510, 1, 0.2f);
            name = D_006C8B40;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00730510);
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730450);
        func_0038CC98(D_00730510);
        if (D_0073050C) {
            CinemaChoice *item = D_00730510;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
