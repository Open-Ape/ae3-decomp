#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;
typedef struct { s128 *vec; int index; } Component;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern int func_001256E0(void *);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00115884(void *, s128);
extern void func_001158B8(void *, s128);
extern s128 func_0044BD80(s128, int, float);
extern int func_00126F2C(u8 *);
extern void func_0038D9CC(UiGroup *, int);
extern void func_0038DBF8(UiGroup *, float, u8);
extern void func_0038DAC8(UiGroup *, int, u32);
extern void func_0014915C(void);
extern void func_0014704C(void);

extern void *D_006A5AA0;
extern u8 *D_006A5AB4;
extern s128 D_007309A0;
extern CinemaName D_006CA8F0, D_006CA910;
extern char D_006CA930[], D_006CA940[], D_006CA950[];
extern int D_00730A08;
extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309D0[];

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_00146AEC(void) {
    Component ref;
    CinemaName name;
    s128 pos;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *owner = D_006A5AA0;
        func_00115884(owner, D_007309A0);
        pos = D_007309A0;
        ref.vec = &pos;
        ref.index = 2;
        pos = func_0044BD80(pos, 2, 0.0f);
        owner = D_006A5AA0;
        func_001158B8(owner, pos);
        D_00730A08 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CA8F0, sizeof(*key));
        func_0038B5C0(m, D_00730A08, D_006CA930, D_006CA940, key);
        func_00125F60(func_00497C90(0), 2, D_006CA950, 0, -1.0f);
    }
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            name = D_006CA910;
            func_00362178(&name);
            func_0038B048(m, D_00730A08);
            if (func_00126F2C(D_006A5AB4)) {
                func_0013296C(cinema(), func_0014915C);
            } else {
                func_0013296C(cinema(), func_0014704C);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_007309B0, 8);
        func_0038DBF8(D_007309B0, D_007309BC, 0);
        func_0038DAC8(D_007309B0, D_007309D0[0], 8);
        func_0038DAC8(D_007309B0, D_007309D0[1], 8);
        if (D_007309BC >= 0.9199999571f) {
            D_007309BC = 1.0f;
        } else {
            D_007309BC += 0.08f;
        }
    }
}
