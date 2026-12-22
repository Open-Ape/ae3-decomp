#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;
/* The clock of the cinema mode. */
typedef struct {
    int unk0;
    f32 seconds;
    int unk8, unkC;
    int frame;
    int unk14;
#ifndef VERSION_SCPS_15096
    f32 frame_f; /* the frame as a float; the Japanese version does not keep it */
#endif
} CinemaClock;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B048(MenuManager *, int);
extern void func_0038BC28(MenuManager *, int, s128);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern int func_001256E0(void *);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0014D800(int);
extern void func_0014E564(void);
extern void func_0014FF60(void);
extern void func_0014FA54(void);

extern CinemaClock *D_006A59F8;
extern CinemaName D_006CB840, D_006CB860;
extern char D_006CB880[], D_006CB608[], D_006CB618[];
extern int D_0073112C;
extern int D_00731168;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline void set_clock(int frame) {
    CinemaClock *clock = D_006A59F8;
    clock->frame = frame;
    clock->seconds = (frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    clock->frame_f = frame;
#endif
}

void func_0014F6D8(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00731168 = func_0038AE10(m, 4, 15);
        __builtin_memcpy(key, &D_006CB840, sizeof(*key));
        func_0038B5C0(m, D_00731168, D_006CB608, D_006CB880, key);
        func_0038BC28(m, D_00731168, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        func_00125F60(func_00497C90(0), 0, D_006CB618, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0))) {
            name = D_006CB860;
            func_00362178(&name);
            func_0038B048(m, D_00731168);
            func_0013296C(cinema(), func_0014E564);
            if (D_0073112C >= 0x383) {
                func_0013296C(cinema(), func_0014FF60);
            } else {
                func_0013296C(cinema(), func_0014FA54);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        func_0014D800(D_0073112C);
        set_clock(D_0073112C);
    }
}
