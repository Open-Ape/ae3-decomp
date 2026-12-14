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
extern void func_0012576C(void *, s128, s128);
extern int func_0026CC60(void);
extern void func_00133D8C(void *);
extern void func_0038BC28(MenuManager *, int, s128);

extern char D_00699D38[];
extern u8 D_006326B0;
extern void *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006C8F20, D_006C8F40, D_006C8F60, D_006C8F80, D_006C8FA0;
extern char D_006C8FC0[], D_006C8B78[], D_006C8B88[];
extern s128 D_00730430, D_00730440;
extern void *D_00730454;
extern int D_00730474;
extern u8 D_0073058C[];
extern int D_00730590;
extern CinemaChoice *D_00730594;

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

void func_001373B4(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_0073058C[1] = 0;
        D_00730590 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C8F20, sizeof(*key));
        func_0038B5C0(m, D_00730590, D_006C8B78, D_006C8FC0, key);
        func_0038B954(m, D_00730590, 1);
        func_0038BC28(m, D_00730590, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730594 = item;
        func_0038C7B4(item, 16, 1, 0);
        func_0038CB18(D_00730594, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730594, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
    }
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_006326B0) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006C8F40;
                func_00362178(&name);
                func_0038B048(m, D_00730590);
                if (func_0038CC8C(D_00730594)) {
                    func_00117AC8(D_006A5AA4, D_00730474, 0);
                    func_0026CCF0(0.1f);
                    func_0013296C(cinema(), func_0013794C);
                } else {
                    func_0013296C(cinema(), func_001367A4);
                }
                D_0073058C[1] = 1;
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                func_0038CB90(D_00730594, 1, 0.2f);
                name = D_006C8F60;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)3) {
                func_0038CB90(D_00730594, 0, 0.2f);
                name = D_006C8F80;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)4) {
                func_0038CB90(D_00730594, 1, 0.2f);
                name = D_006C8FA0;
                func_00362178(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0012576C(func_00497C90(0), D_00730430, D_00730440);
        func_0038CCB0(D_00730594);
    }
    if (in_phase(cinema(), 3)) {
        func_0038CC98(D_00730594);
        func_00133D8C(D_00730454);
        if (skipped()) {
            CinemaChoice *item = D_00730594;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (D_0073058C[1]) {
            CinemaChoice *item = D_00730594;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
