#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;
typedef struct {
    s32 pad0;
    float step;
    u8 pad8[8];
    int frame;
    int pad14;
    float time;
} CinemaClock;

extern MenuManager *D_006A5B08;
extern CinemaClock *D_006A59F8;
extern char D_00699D38[];
extern CinemaName D_006C95D0, D_006C9610, D_006C9630, D_006C95F0, D_006C9650, D_006C9670;
extern char D_006C9690[], D_006C96A0[], D_006C95B0[], D_006C95C0[];
extern s16 D_007306A8, D_007306AA;
extern u8 D_00730708;
extern int D_00730704, D_0073070C;

void func_0038ADB4(MenuManager *);
int func_0038AE10(MenuManager *, int, int);
void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
void func_0038BC28(MenuManager *, int, s128);
void func_0038B048(MenuManager *, int);
s32 **func_00497C90(int);
void func_00125F60(void *, int, void *, int, float);
void func_00125E90(void *, int);
void func_00125EC8(void *);
int func_00124FCC(void *);
int func_00125078(void *);
void *func_0038AA78(void *, int);
s32 func_00362178(CinemaName *);
void func_0013296C(CinemaState *, void (*)(void));
void func_0013273C(void *, float, float, float);
void func_0013B238(int);
void func_0013C220(void);
void func_0013D600(void);

static inline MenuManager *manager(void)
{
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0013BC54(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        int frame;
        D_00730708 = 1;
        D_00730704 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006C95D0, sizeof(*key));
        func_0038B5C0(m, D_00730704, D_006C95B0, D_006C9690, key);
        func_0038BC28(m, D_00730704, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        func_00125F60(func_00497C90(0), 0, D_006C95C0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        frame = D_007306A8;
        D_006A59F8->frame = frame;
#ifndef VERSION_SCPS_15096
        D_006A59F8->time = (float)frame;
#endif
        D_006A59F8->step = (frame + 1) * 0.016666666f;
        D_0073070C = frame;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad = D_00699D38;
        int back = func_00124FCC(func_00497C90(0));
        int forward = func_00125078(func_00497C90(0));
        if (D_00730708) {
            if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006C95F0;
                func_00362178(&name);
                func_0038B048(m, D_00730704);
                D_00730708 = 0;
                func_00125F60(func_00497C90(0), 1, D_006C96A0, 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
            } else if (func_0038AA78(pad, 0) == (void *)6) {
                name = D_006C9610;
                func_00362178(&name);
                func_0038B048(m, D_00730704);
                D_00730708 = 0;
                func_00125F60(func_00497C90(0), 1, D_006C96A0, 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
            } else if ((func_0038AA78(pad, 0) == (void *)7) |
                       (func_0038AA78(pad, 0) == (void *)8)) {
                name = D_006C9630;
                func_00362178(&name);
                func_0038B048(m, D_00730704);
                D_00730708 = 0;
                func_00125F60(func_00497C90(0), 1, D_006C96A0, 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
            }
        } else if (func_0038AA78(pad, 0) == (void *)5) {
            name = D_006C9650;
            func_00362178(&name);
            D_007306A8 = D_0073070C;
            func_0013296C(cinema(), func_0013C220);
        } else if (func_0038AA78(pad, 0) == (void *)10) {
            func_00125EC8(func_00497C90(0));
        } else if (func_0038AA78(pad, 0) == (void *)6) {
            name = D_006C9670;
            func_00362178(&name);
            func_0013296C(cinema(), func_0013D600);
        } else if (back > 0) {
            D_0073070C -= back;
            if (D_0073070C <= D_007306AA)
                D_0073070C = D_007306AA;
        } else if (forward > 0) {
            D_0073070C += forward;
            if (D_0073070C >= 899)
                D_0073070C = 899;
        }
    }
    if (in_phase(cinema(), 2))
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        int frame;
        func_0013B238(D_0073070C);
        frame = D_0073070C;
        D_006A59F8->frame = frame;
#ifndef VERSION_SCPS_15096
        D_006A59F8->time = (float)frame;
#endif
        D_006A59F8->step = (frame + 1) * 0.016666666f;
    }
}
