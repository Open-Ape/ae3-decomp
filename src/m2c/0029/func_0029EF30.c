#include "common.h"
#include "m2c_macros.h"

typedef struct {
    void (*callback)(void);
    u8 initialized;
} Task;

void func_0028419C(void);
void func_0029FFB0(void);
void func_0038BE60(Task *, void (*)(void));
f32 func_0038BEC8(Task *, f32, f32, f32);
void func_00536990(void *, u8);
void func_00536F1C(void *, s32);
void func_00537CAC(void *, f32);
void func_00538AE0(void *, f32, f32);
void func_005391A4(void *, f32);
void func_0053A288(void *, f32);
extern Task D_006925C8;
extern void *D_006925DC;
extern void *D_006925E4;
extern void *D_006925EC;
extern void *D_006925F8;
extern void *D_006925FC;
extern void *D_00692604;
extern f32 D_0073FE68;
extern f32 D_0073FE6C;
extern f32 D_0073FE74;

void func_0029EF30(void)
{
    Task *task = &D_006925C8;

    if (task->initialized == 0) {
        D_0073FE6C = 1.0f;
        task->initialized = 1;
    }
    func_0028419C();
    if (D_0073FE6C <= 0.0f) {
        func_0038BE60(&D_006925C8, func_0029FFB0);
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_0053A288(D_00692604, D_0073FE74);
    func_005391A4(D_006925FC, D_0073FE74);
    func_00538AE0(D_006925F8, D_0073FE6C, D_0073FE6C);
    func_00537CAC(D_006925EC, D_0073FE68);
    D_0073FE6C = func_0038BEC8(&D_006925C8, D_0073FE6C, 0.08f, 0.0f);
    D_0073FE74 = func_0038BEC8(&D_006925C8, D_0073FE74, 0.16f, 0.0f);
}
