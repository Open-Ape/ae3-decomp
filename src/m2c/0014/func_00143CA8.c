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
extern void func_0013FFC8(int);
extern void _ZdlPv(void *);
extern void func_00145820(void);
extern void func_00145B58(void);
extern void func_00143314(void);
extern void func_0013FEA0(void);
extern f32 func_00117B04(void *, int, int, float);
extern void func_00117A28(void *, int, s128);
extern void func_0012576C(void *, s128, s128);
extern int func_0026CC60(void);

typedef struct {
    int unk0;
    float unk4;
    int unk8;
    int count;
    int frame;
    int unk14;
    float time;
} Camera;

extern char D_00699D38[];
extern u8 D_00632748;
extern Camera *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA1D0, D_006CA1F0, D_006CA210, D_006CA230, D_006CA250;
extern char D_006CA270[], D_006C9D40[], D_006C9D50[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0, D_007308A4;
extern int D_007308AC;
extern u8 D_00730940;
extern CinemaChoice *D_00730944;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_00143CA8(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        func_00117B04(D_006A5AA4, D_007307C4, 1, 1.0f);
        D_007308AC = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CA1D0, sizeof(*key));
        func_0038B5C0(m, D_007308AC, D_006C9D40, D_006CA270, key);
        func_0038B954(m, D_007308AC, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730944 = item;
        func_0038C7B4(item, 16, 1, 0);
        func_0038CB18(D_00730944, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730944, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_00730940 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9 && func_0038AA78(pad, 0) == (void *)5) {
            release_state_register();
            name = D_006CA1F0;
            func_00362178(&name);
            func_0038B048(m, D_007308AC);
            D_007308AC = -1;
            D_00730940 = 1;
            if (func_0038CC8C(D_00730944)) {
                D_007308A0 = D_007308A4;
                if (D_007308A4 >= D_006A59F8->count - 1) {
                    func_0013296C(cinema(), func_00145820);
                } else {
                    func_0013296C(cinema(), func_00145B58);
                }
            } else {
                Camera *cam;
                int frame;
                void *cast = D_006A5AA4;
                func_00117A28(cast, D_007307C4, D_00730880);
                frame = D_007308A0;
                cam = D_006A59F8;
                cam->frame = frame;
#ifndef VERSION_SCPS_15096
                cam->time = frame;
#endif
                cam->unk4 = (frame + 1) * 0.016666666f;
                func_0013296C(cinema(), func_00143314);
            }
        }
        if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_00730944, 1, 0.2f);
            name = D_006CA210;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_00730944, 0, 0.2f);
            name = D_006CA230;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_00730944, 1, 0.2f);
            name = D_006CA250;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0012576C(func_00497C90(0), D_00730880, D_00730890);
        func_0013FFC8(D_007308A4);
        func_0038CCB0(D_00730944);
    }
    if (in_phase(cinema(), 3)) {
        func_0038CC98(D_00730944);
        if (skipped()) {
            CinemaChoice *item = D_00730944;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
            func_0013296C(cinema(), func_0013FEA0);
        }
        if (D_00730940) {
            CinemaChoice *item = D_00730944;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
