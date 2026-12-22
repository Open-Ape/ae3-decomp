#include "cinema_state.h"

/* The first and last frames are read together at startup. */
typedef struct { u8 pad[0x20]; int first, last; } Clip;
typedef struct { u8 pad[4]; f32 seconds; u8 pad8[8]; int frame; u8 pad14[4]; f32 frameF; } Camera;
typedef struct { s128 words[2]; } CinemaName;

void func_001155EC(void *, int, int);
void func_00116970(void *, int);
void func_00125E90(void *, int);
void func_0013273C(Camera *, f32, f32, f32);
void func_0013296C(CinemaState *, void (*)(void));
void func_00133D8C(int);
void func_00139EFC(void);
void func_0013AEB0(void);
int func_0026CC60(void);
void func_0026CD6C(f32);
s32 func_00362178(const CinemaName *);
int func_0038AA78(void *, int);
void *func_00497C90(int);

extern u8 D_006326B0;
extern char D_00699D38[];
extern Camera *D_006A59F8;
extern void *D_006A5AA0, *D_006A5AA4;
extern CinemaName D_006C92A0;
extern Clip D_00730430;
extern int D_00730470, D_00730660, D_00730664, D_00730668;

/* matching device: truncate the inverted skip test to a byte. */
static inline u8 skipped(void)
{
    if (D_006326B0)
        return func_0026CC60() ^ 1;
    return 0;
}

void func_00139B60(void)
{
    CinemaName name;
    if (start(cinema())) {
        func_0026CD6C(0.1f);
        func_00125E90(func_00497C90(0), 8);
        D_00730660 = D_00730430.first;
        D_00730664 = D_00730430.last;
        D_00730668 = D_00730470;
    }
    /* matching device: retain the startup save and separate the phase lookup. */
    release_state_register();
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        if (func_0038AA78(D_00699D38, 0) != 9) {
            if (func_0038AA78(D_00699D38, 0) == 5) {
                ++D_00730660;
            } else if (func_0038AA78(D_00699D38, 0) == 6) {
                name = D_006C92A0;
                func_00362178(&name);
                D_00730660 = D_00730664;
            }
        }
        func_001155EC(D_006A5AA0, D_00730668, D_00730660);
        func_00116970(D_006A5AA4, D_00730660);
        int frame = D_00730660;
        Camera *cam = D_006A59F8;
        cam->frame = frame;
#ifndef VERSION_SCPS_15096
        cam->frameF = frame;
#endif
        cam->seconds = (frame + 1) * (1.0f / 60.0f);
    }
    if (in_phase(cinema(), 2))
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730660);
        if (skipped())
            func_0013296C(cinema(), func_0013AEB0);
        int last = D_00730664;
        if (D_00730660 >= last)
            func_0013296C(cinema(), func_00139EFC);
        if (!D_006326B0)
            ++D_00730660;
    }
}
