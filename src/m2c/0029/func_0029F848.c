#include "common.h"
typedef struct { void (*callback)(void); _Bool initialized; } Task;
typedef struct { u8 pad[8]; f32 start, unused, end; } Gauge;

void func_0027F7FC(s32, int);
void ***func_00281870(void);
s32 func_00281994(void ***);
void func_0028419C(void);
void func_002A0F80(void);
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void func_0038BE60(Task *, void (*)(void));
f32 func_0038BEC8(Task *, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536F1C(s32, u8);
void func_00537CAC(s32, f32);
void func_00538558(void *, f32, f32);
void func_0053A288(s32, f32);
void func_0053A330(s32, f32);
extern void * D_006925C0;
extern Task D_006925C8;
extern Gauge *D_006925DC;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern void *D_006925F4;
extern s32 D_00692604;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern f32 D_0073FE68;
extern f32 D_0073FE74;

static inline s32 truncated(f32 value) { return (s32)value; }

void func_0029F848(void)
{
    if (D_006925C8.initialized == 0) {
        D_0073FE68 = 1.0f;
        D_006925C8.initialized = 1U;
    }
    func_0028419C();
    int last = truncated(D_006925DC->end * 100.0f);
    int first = truncated(D_006925DC->start * 100.0f);
    int aligned = last == first;
    if (D_0073FE74 <= 0.0f && aligned) {
        func_0053A330(D_00692604, 0.0f);
        func_0038BE60(&D_006925C8, func_002A0F80);
        s32 target = D_006A3318;
        D_006925C0 = 0;
        func_002ABCA0(target, 1.0f, 0.08f);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
        func_0027F7FC(func_00281994(func_00281870()), 0);
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_00538558(D_006925F4, D_0073FE68, D_0073FE68);
    func_00537CAC(D_006925EC, D_0073FE68);
    func_0053A288(D_00692604, D_0073FE74);
    D_0073FE68 = func_0038BEC8(&D_006925C8, D_0073FE68, 0.08f, 0);
    D_0073FE74 = func_0038BEC8(&D_006925C8, D_0073FE74, 0.16f, 0);
}
