#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_00125EC8(void *);
extern int func_001256E0(void *);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern void func_0013FA78(u8);
extern s128 func_00117A54(void *, int);
extern void func_00118104(void *);
extern void func_00118114(void *, int, int, int);
extern void func_001169DC(void *, int, int);
extern int func_0026CC60(void);
extern void func_0013FEA0(void);
extern void func_00142C70(void);
extern void func_0014389C(void);
extern void func_00117A28(void *, int, s128);
extern void func_0012576C(void *, s128, s128);

extern char D_00699D38[];
extern u8 D_00632748;
extern void *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA0F0, D_006CA110, D_006CA130, D_006CA150;
extern char D_006CA170[], D_006C9D40[], D_006C9D50[], D_006CA180[];
extern s32 D_006496FC;
extern int D_007307C4;
extern s128 D_007307E0, D_00730880, D_00730890;
extern int D_007308A0;
extern int D_007308AC;
extern u8 D_00730934;
#define ACCEPTED D_00730934
#define ACTIVE (*(&D_00730934 + 1))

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

static inline u8 skipped(void) {
    if (D_00632748) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_00143314(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *cast = D_006A5AA4;
        ACTIVE = 1;
        ACCEPTED = 0;
        D_00730880 = D_007307E0 = func_00117A54(cast, D_007307C4);
        func_0013FA78(0);
        D_007308AC = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CA0F0, sizeof(*key));
        func_0038B5C0(m, D_007308AC, D_006C9D40, D_006CA170, key);
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (!(D_006496FC & 2)) {
            if (func_001256E0(func_00497C90(0)) & ACTIVE) {
                name = D_006CA110;
                func_00362178(&name);
                func_0038B048(m, D_007308AC);
                D_007308AC = -1;
                func_00125F60(func_00497C90(0), 1, D_006CA180, 0, -2.0f);
                func_00125E90(func_00497C90(0), 4);
                ACTIVE = 0;
            } else if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006CA130;
                func_00362178(&name);
                ACCEPTED = 1;
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                name = D_006CA150;
                func_00362178(&name);
                if (D_007308AC != -1) {
                    func_0038B048(m, D_007308AC);
                }
                func_0013296C(cinema(), func_00142C70);
                {
                    void *cast = D_006A5AA4;
                    func_00117A28(cast, D_007307C4, D_00730880);
                }
            } else if (func_0038AA78(pad, 0) == (void *)10) {
                func_00125EC8(func_00497C90(0));
            }
        }
        if (!ACTIVE) {
            func_00118114(D_006A5AA4, D_007307C4, 1, 1);
            func_0013FA78(1);
        } else {
            func_00118104(D_006A5AA4);
        }
    }
    if (in_phase(cinema(), 2)) {
        s128 pos;
        void *cast;
        release_state_register();
        cast = D_006A5AA4;
        pos = func_00117A54(cast, D_007307C4);
        func_0012576C(func_00497C90(0), D_00730880, pos);
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        } else if (ACCEPTED) {
            s128 *dst = &D_00730890;
            *dst = func_00117A54(D_006A5AA4, D_007307C4);
            func_0013296C(cinema(), func_0014389C);
        }
    }
}
