#include "common.h"
typedef struct { s128 lo, hi; } Key;
typedef struct { void (*callback)(void); _Bool initialized; } Task;
typedef struct { u8 pad[8]; float start, unused, end; } Gauge;

static inline s32 truncated(f32 value) { return (s32)value; }

void func_002084F4();
void func_00208554();
void func_002085B4();
s32 func_00236674();
s32 func_00236878();
s32 func_00236928();
void func_0027F7FC();
void ***func_00281870(void);
s32 func_00281994();
void func_0028419C();
void func_002A0F80();
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void func_0038BE60(Task *, void (*)());
f32 func_0038BEC8(Task *, f32, f32, f32);
void func_00536990();
void func_00536F1C();
void func_00537CAC(s32, f32);
void func_00538558(void *, f32, f32);
void func_0053A288(s32, f32);
/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline _Bool isDemo(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline _Bool isDemo(void) { return D_00647930; }
#endif
extern void * D_006925C0;
extern Task D_006925C8;
extern Gauge *D_006925DC;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern void *D_006925F4;
extern s32 D_00692604;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern Key D_006F3440;
extern Key D_006F3460;
extern Key D_006F3480;
extern f32 D_0073FE68;
extern f32 D_0073FE74;
extern u8 D_0073FE9C;

void func_0029F5B8(void) {
    Key key;
    int same;

    if (D_006925C8.initialized == 0) {
        D_0073FE68 = 1.0f;
        D_006925C8.initialized = 1U;
    }
    func_0028419C();
    same = truncated(D_006925DC->end * 100.0f) == truncated(D_006925DC->start * 100.0f);
    if (D_0073FE74 <= 0.0f && same) {
        func_0038BE60(&D_006925C8, func_002A0F80);
        s32 target = D_006A3318;
        D_006925C0 = 0;
        func_002ABCA0(target, 1.0f, 0.08f);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
        func_0027F7FC(func_00281994(func_00281870()), 0);
        if (isDemo()) {
            key = D_006F3440;
            func_002085B4(&key);
        } else if (func_00236928()) {
            key = D_006F3460;
            func_002085B4(&key);
        } else if (func_00236878()) {
            if (D_0073FE9C)
                func_00208554();
            else
                func_002084F4();
        } else if (func_00236674()) {
            key = D_006F3480;
            func_002085B4(&key);
        } else {
            func_002084F4();
        }
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 1);
    func_00538558(D_006925F4, D_0073FE68, D_0073FE68);
    func_00537CAC(D_006925EC, D_0073FE68);
    func_0053A288(D_00692604, D_0073FE74);
    D_0073FE68 = func_0038BEC8(&D_006925C8, D_0073FE68, 0.08f, 0);
    D_0073FE74 = func_0038BEC8(&D_006925C8, D_0073FE74, 0.16f, 0);
}
