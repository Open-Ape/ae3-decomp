#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    int unk0;
    float unk4;
    int unk8;
    int count;
    int frame;
    int unk14;
    float time;
} Camera;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern s32 **func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void func_00125EC8(void *);
extern int func_001256E0(void *);
extern void *func_0038AA78(void *, int);
extern s32 func_00362178(CinemaName *);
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
extern void func_00141CC8(void);
extern void func_00143314(void);
extern f32 func_00117B04(void *, int, int, float);
extern int func_00124FCC(void *);
extern int func_00125078(void *);
extern void func_00117A28(void *, int, s128);
extern void func_0012576C(void *, s128, s128);

extern char D_00699D38[];
extern u8 D_00632748;
extern Camera *D_006A59F8;
extern void *D_006A5AA4;
extern CinemaName D_006CA020, D_006CA040, D_006CA060, D_006CA080, D_006CA0A0;
extern char D_006CA0C0[], D_006C9D40[], D_006C9D50[], D_006CA0D0[];
extern s32 D_006496FC;
extern int D_007307C4;
extern s128 D_007307E0, D_00730880, D_00730890;
extern int D_007308A0;
extern int D_007308AC;
extern _Bool D_00730918;
extern _Bool D_00730919;
#define ACCEPTED D_00730918
#define ACTIVE D_00730919
extern s8 D_00730910;
extern int D_00730930;
extern int D_007308A4;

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

void func_00142C70(void) {
    CinemaName name;
    MenuManager *m;
    if (!D_00730910) {
        D_00730910 = 1;
    }
    m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        Camera *cam;
        int frame = D_007308A0;
        void *owner;

        D_00730930 = frame;
        cam = D_006A59F8;
        owner = D_006A5AA4;
        cam->frame = frame;
#ifndef VERSION_SCPS_15096
        cam->time = frame;
#endif
        cam->unk4 = (frame + 1) * 0.016666666f;
        ACTIVE = 1;
        ACCEPTED = 0;
        func_00117B04(owner, D_007307C4, 1, 1.0f);
        func_0013FA78(0);
        D_007308AC = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006CA020, sizeof(*key));
        func_0038B5C0(m, D_007308AC, D_006C9D40, D_006CA0C0, key);
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        u8 active;
        if (D_00632748) return;
        pad = D_00699D38;
        if (!(D_006496FC & 2)) {
            if (func_001256E0(func_00497C90(0)) & ACTIVE) {
                name = D_006CA040;
                func_00362178(&name);
                func_0038B048(m, D_007308AC);
                D_007308AC = -1;
                func_00125F60(func_00497C90(0), 1, D_006CA0D0, 0, -2.0f);
                func_00125E90(func_00497C90(0), 4);
                ACTIVE = 0;
            } else if (func_0038AA78(pad, 0) == (void *)5) {
                if (D_007308A0 != D_00730930) {
                    name = D_006CA060;
                    func_00362178(&name);
                    ACCEPTED = 1;
                } else {
                    name = D_006CA080;
                    func_00362178(&name);
                }
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                Camera *cam;
                int frame;
                name = D_006CA0A0;
                func_00362178(&name);
                func_0013296C(cinema(), func_00141CC8);
                frame = D_007308A0;
                cam = D_006A59F8;
                cam->frame = frame;
#ifndef VERSION_SCPS_15096
                cam->time = frame;
#endif
                cam->unk4 = (frame + 1) * 0.016666666f;
            } else if (!(active = ACTIVE)) {
                int back = func_00124FCC(func_00497C90(0));
                int ahead = func_00125078(func_00497C90(0));
                if (func_0038AA78(pad, 0) == (void *)10) {
                    func_00125EC8(func_00497C90(0));
                } else if (back > 0) {
                    Camera *cam = D_006A59F8;
                    int first = D_007308A0;
                    int frame = D_00730930 - back;
                    frame = first < frame ? frame : first;
                    D_00730930 = frame;
                    cam->frame = frame;
#ifndef VERSION_SCPS_15096
                    cam->time = frame;
#endif
                    cam->unk4 = (frame + 1) * 0.016666666f;
                } else if (ahead > 0) {
                    register Camera *cam asm("t3"); /* matching device: register pin */
                    int frame = D_00730930 + ahead;
                    int last;
                    cam = D_006A59F8;
                    last = cam->count - 1;
                    frame = frame < last ? frame : last;
                    D_00730930 = frame;
                    cam->frame = frame;
#ifndef VERSION_SCPS_15096
                    cam->time = frame;
#endif
                    cam->unk4 = (frame + 1) * 0.016666666f;
                }
                func_0013FA78(1);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013FEA0);
        } else if (ACCEPTED) {
            D_007308A4 = D_00730930;
            func_0013296C(cinema(), func_00143314);
        }
    }
}
