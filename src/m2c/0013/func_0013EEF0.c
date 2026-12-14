#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct Panel Panel;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void *func_00497C90(int);
extern void *func_00498AB8(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_0026CD6C(f32);
extern int func_001256E0(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0012396C();
extern void func_0012397C();
extern void func_00123984(Panel *, int, int);
extern u8 func_0012395C(void *);
extern void func_00124AA0(Panel *);
extern void func_001238A4(void *);
extern void func_00123D54(Panel *);
extern void _ZdlPv(void *);
extern void func_0013F6F0(void);
extern void func_0013E464(void);

extern CinemaName D_006C9B60;
extern char D_006C9B10[], D_006C9B80[], D_006C9B30[];
extern Panel *D_0073078C;
extern int D_007307A0;
extern u8 D_007307A4;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0013EEF0(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        Panel *panel = _Znwj(0x60);
        func_0012396C(panel);
        D_0073078C = panel;
        func_00123984(panel, 3, 15);
        D_007307A0 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006C9B60, sizeof(*key));
        func_0038B5C0(m, D_007307A0, D_006C9B10, D_006C9B80, key);
        func_00125F60(func_00497C90(0), 0, D_006C9B30, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CD6C(0.1f);
        D_007307A4 = 0;
    }
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            func_0038B048(m, D_007307A0);
            D_007307A0 = -1;
            D_007307A4 = 1;
            if (func_0012395C(func_00498AB8(0))) {
                func_0013296C(cinema(), func_0013F6F0);
            } else {
                func_0013296C(cinema(), func_0013E464);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_00124AA0(D_0073078C);
    }
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        if (D_007307A4) {
            Panel *panel;
            func_00123D54(D_0073078C);
            panel = D_0073078C;
            if (panel) {
                func_0012397C(panel);
                _ZdlPv(panel);
            }
        }
    }
}
