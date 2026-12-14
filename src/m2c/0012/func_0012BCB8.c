#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void *func_00497C90(int);
extern void *func_00498A38(int);
extern int func_001256E0(void *);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_001329F4(CinemaState *, int);
extern void func_0026CD6C(f32);
extern void func_0026CCF0(f32);
extern int func_0026CC60(void);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void *func_002716BC(void);
extern void func_00371424(void *, CinemaName *, int);
extern void func_001309FC(void *, int);
extern void func_00130BE8(void *);
extern void func_00129340(void);

extern void *D_006A5AAC;
extern CinemaName D_006C6A20, D_006C6A40, D_006C6A60, D_006C6A80;
extern char D_006C68F0[], D_006C6AA0[];
extern int D_0072F25C;
extern u8 D_0072F260;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0012BCB8(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_0072F25C = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006C6A20, sizeof(*key));
        func_0038B5C0(m, D_0072F25C, D_006C68F0, D_006C6AA0, key);
        D_0072F260 = 0;
        func_0026CD6C(0.1f);
        name = D_006C6A40;
        func_00362178(&name);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            func_0026CCF0(0.2f);
            name = D_006C6A60;
            func_00362178(&name);
            D_0072F260 = 1;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0072F260) {
            if (!func_0026CC60()) {
                void *target = func_002716BC();
                name = D_006C6A80;
                func_00371424(target, &name, 1);
                func_0038B048(m, D_0072F25C);
                func_0013296C(cinema(), func_00129340);
                func_001329F4(cinema(), 1);
                func_001309FC(D_006A5AAC, 0x63);
                func_00130BE8(D_006A5AAC);
            }
        }
    }
}
