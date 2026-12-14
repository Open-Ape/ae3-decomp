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
extern int func_0026CC60(void);
extern void func_0038BC28(MenuManager *, int, s128);

extern char D_00699D38[];
extern u8 D_006326B0;
typedef struct { int unk0; float step; int unk8; int frames; } CinemaCamera;
typedef struct { s8 pad[0x6C]; s8 seen[0x16]; s8 done; } CinemaSave;
extern CinemaCamera *D_006A59F8;
extern void *D_006A5AA0;
extern void *D_006A5AA4;
extern void *D_006A5AAC;
extern void *D_006A5BA0;
extern CinemaName D_006C9380, D_006C93A0, D_006C93C0, D_006C93E0, D_006C9400, D_006C9420;
extern char D_006C9440[], D_006C8B78[], D_006C8B88[];
extern int D_00730454;
extern s128 D_00730460;
extern int D_00730470;
extern int D_00730474;
extern u8 D_007304B4;
extern int D_0073067C;
extern u8 D_00730680;
extern int D_00730684;
extern CinemaChoice *D_00730688;
extern void func_00133D8C(int);
extern void func_00117A28(void *, int, s128);
extern void func_00117B8C(void *, int, CinemaName *, float);
extern void func_001352DC(void);
extern s128 func_0011589C(void *);
extern void func_001156B8(void *, int, int, s128);
extern s128 func_001158D0(void *);
extern void func_00115738(void *, int, int, s128);
extern f32 func_00115904(void *);
extern void func_001157E4(void *, int, int, f32);
extern s8 *func_0012FB3C(void *);
extern void func_001560B0(void *);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline void place(void *c, s128 v) { func_00117A28(c, D_00730474, v); }
static inline void face(void *c, CinemaName *n, float f) { func_00117B8C(c, D_00730474, n, f); }
static inline u8 phase1(CinemaState *s) { return s->phase == 1; }
static inline u8 skipped(void) {
    if (D_006326B0) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_0013A4C4(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730680 = 0;
        D_0073067C = 0;
        D_00730684 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C9380, sizeof(*key));
        func_0038B5C0(m, D_00730684, D_006C8B78, D_006C9440, key);
        func_0038B954(m, D_00730684, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730688 = item;
        func_0038C7B4(item, 16, 1, 0);
        func_0038CB18(D_00730688, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730688, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
    }
    cinema();
    if (phase1(cinema())) {
        char *pad;
        if (D_006326B0) return;
        pad = D_00699D38;
        if (func_0038AA78(pad, 0) != (void *)9) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006C93A0;
                func_00362178(&name);
                func_0038B048(m, D_00730684);
                if (func_0038CC8C(D_00730688)) {
                    place(D_006A5AA4, D_00730460);
                    name = D_006C93C0;
                    face(D_006A5AA4, &name, 1.0f);
                    func_0026CCF0(0.1f);
                    D_007304B4 = 1;
                    func_0013296C(cinema(), func_001352DC);
                } else {
                    CinemaSave *save;
                    s32 i = D_00730454;
                    for (;;) {
                        if (i >= D_006A59F8->frames) {
                    save = (CinemaSave *)func_0012FB3C(D_006A5AAC);
                    ((CinemaSave *)(D_00730470 + (int)save))->seen[0] = 1;
                    func_001560B0(D_006A5BA0);
                    func_0013296C(cinema(), func_0013AEB0);
                    save->done = 1;
                            break;
                        }
                        func_001156B8(D_006A5AA0, D_00730470, i, func_0011589C(D_006A5AA0));
                        func_00115738(D_006A5AA0, D_00730470, i, func_001158D0(D_006A5AA0));
                        func_001157E4(D_006A5AA0, D_00730470, i, func_00115904(D_006A5AA0));
                        i++;
                    }
                }
                D_00730680 = 1;
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                func_0038CB90(D_00730688, 1, 0.2f);
                name = D_006C93E0;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)3) {
                func_0038CB90(D_00730688, 0, 0.2f);
                name = D_006C9400;
                func_00362178(&name);
            } else if (func_0038AA78(pad, 0) == (void *)4) {
                func_0038CB90(D_00730688, 1, 0.2f);
                name = D_006C9420;
                func_00362178(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038CCB0(D_00730688);
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730454);
        func_0038CC98(D_00730688);
        if (skipped()) {
            CinemaChoice *item = D_00730688;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (D_00730680) {
            CinemaChoice *item = D_00730688;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
