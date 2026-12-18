#include "common.h"
#include "m2c_macros.h"

typedef struct { void (*callback)(void); u8 initialized; } Task;
typedef struct Gauge Gauge;
typedef struct Display Display;

s32 func_00236878(void);
void func_0028419C(void);
void func_0038BE60(Task *, void (*)(void));
f32 func_0038BEB0(Task *, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536F1C(s32, u8);
void func_00537CAC(Display *, f32);
void func_00538558(void *, f32, f32);
void func_0053A288(s32, f32);
void func_0053A330(s32, f32);
void func_0029FB8C(void);

extern Task D_006925C8;
extern u8 D_006925CC;
extern Gauge *D_006925DC;
extern s32 D_006925E4;
extern Display *D_006925EC;
extern void *D_006925F4;
extern s32 D_00692604;
extern f32 D_0073FE68;
extern f32 D_0073FE74;

void func_0029FE18(void)
{
    s32 mode;
    void *p;

    if (D_006925CC == 0) {
        D_0073FE68 = 0.0f;
        D_0073FE74 = 0.0f;
        /* matching device: with -fno-schedule-insns the two reads share the address setup. */
        if (func_00236878()) {
            p = D_006925F4;
            mode = 3;
        } else {
            p = D_006925F4;
            mode = 2;
        }
        M2C_FIELD(p, s32 *, 0x20) = mode;
        M2C_FIELD(p, f32 *, 0x1C) = 0.0f;
        M2C_FIELD(p, s32 *, 0x10) = 0;
        M2C_FIELD(p, s8 *, 0x18) = 0;
        func_0053A330(D_00692604, 1.0f);
        D_006925CC = 1;
    }
    func_0028419C();
    if ((D_0073FE68 >= 1.0f) & (D_0073FE74 >= 1.0f)) {
        func_0038BE60(&D_006925C8, func_0029FB8C);
    }
    func_00536990(D_006925DC, 1);
    func_00536F1C(D_006925E4, 0);
    func_0053A288(D_00692604, D_0073FE74);
    func_00538558(D_006925F4, 0.0f, D_0073FE68);
    func_00537CAC(D_006925EC, D_0073FE68);
    D_0073FE68 = func_0038BEB0(&D_006925C8, D_0073FE68, 0.08f, 1.0f);
    D_0073FE74 = func_0038BEB0(&D_006925C8, D_0073FE74, 0.16f, 1.0f);
}
