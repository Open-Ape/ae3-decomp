#include "cinema_state.h"
#include "m2c_macros.h"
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
extern M2C_UNK **func_00497C90(s32);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern s32 func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void _ZdlPv(void *);
extern int D_007307C4, D_007308A0;
extern void *D_006A5AA4;
extern s128 D_00730890;
extern void func_0013FFC8(int);
extern int D_00730964;
extern void *D_006A5AAC;
extern s32 func_0012FB3C(void *);
extern s128 func_00117AA0(void *, int);
extern void func_001171B4(void *, int, int, int, s128, s128, s128);
extern void func_00141CC8(void);
extern void func_00146114(void);
extern void func_0013FEA0(void);

extern int func_0026CC60(void);


typedef struct { int unk0; float step; int unk8; int frames; int unk10; int unk14; float unk18; } CinemaCamera;
extern s128 func_00117A54(void *, int);
extern void func_00145820(void);
extern void func_00145B58(void);
extern void func_00144304(void);
extern void func_0013FEA0(void);
extern void func_0013FFC8(int);
extern char D_00699D38[];
extern u8 D_00632748;
extern CinemaCamera *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA380, D_006CA3A0, D_006CA3C0, D_006CA3E0, D_006CA400;
extern char D_006CA270[], D_006C9D40[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0;
extern int D_007308A4;
extern int D_007308AC;
extern u8 D_00730954;
extern CinemaChoice *D_00730958;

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

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

void func_00145234(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_007308AC = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CA380, sizeof(*key));
        func_0038B5C0(m, D_007308AC, D_006C9D40, D_006CA270, key);
        func_0038B954(m, D_007308AC, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730958 = item;
        func_0038C7B4(item, 16, 1, 0);
        func_0038CB18(D_00730958, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730958, 1, 1.0f);
        D_00730954 = 0;
        func_00125E90(func_00497C90(0), 1);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                release_state_register();
                name = D_006CA3A0;
                func_00362178(&name);
                func_0038B048(m, D_007308AC);
                D_007308AC = -1;
                if (func_0038CC8C(D_00730958)) {
                    s128 pos;
                    void *cast = D_006A5AA4;
                    D_00730954 = 1;
                    pos = func_00117A54(cast, D_007307C4);
                    D_00730890 = pos;
                    D_00730880 = pos;
                    D_007308A0 = D_007308A4;
                    if (D_007308A4 >= D_006A59F8->frames - 1) {
                        func_0013296C(cinema(), func_00145820);
                    } else {
                        func_0013296C(cinema(), func_00145B58);
                    }
                } else {
                    D_006A59F8->unk10 = D_007308A0;
#ifndef VERSION_SCPS_15096
                    D_006A59F8->unk18 = D_007308A0;
#endif
                    D_006A59F8->step = (D_007308A0 + 1) * 0.016666666f;
                    func_0013296C(cinema(), func_00144304);
                }
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                func_0038CB90(D_00730958, 1, 0.2f);
                name = D_006CA3C0;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)3) {
                func_0038CB90(D_00730958, 0, 0.2f);
                name = D_006CA3E0;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)4) {
                func_0038CB90(D_00730958, 1, 0.2f);
                name = D_006CA400;
                func_00362178(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00730958);
        func_0013FFC8(D_007308A4);
    }
    if (in_phase(cinema(), 3)) {
        func_0038CC98(D_00730958);
        if (D_00730954) {
            CinemaChoice *item = D_00730958;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
        if (skipped()) {
            CinemaChoice *item = D_00730958;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
            func_0013296C(cinema(), func_0013FEA0);
        }
    }
}
