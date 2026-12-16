#include "common.h"
typedef struct { void (*callback)(void); u8 initialized; } Task;
typedef struct { u8 pad[8]; f32 start, unused, end; } Gauge;

void func_0027F7FC(s32, int);
void ***func_00281870(void);
s32 func_00281994(void ***);
void func_0028419C(void);
void func_002A0F80(void);
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
void func_0038BE60(Task *, void (*)(void));
void func_0038C44C(s32, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536AF0();
void func_00536F1C(s32, u8);
void func_00537CAC(s32, f32);
void func_005399F8(s32, f32, f32);
void func_0053A288(s32, f32);
void func_0053A520(s32, f32);
extern s32 D_006925C0;
extern Task D_006925C8;
extern s32 D_006925D4;
extern Gauge *D_006925DC;
extern s32 D_006925E0;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern s32 D_00692600;
extern s32 D_00692604;
extern s32 D_00692608;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern f32 D_0073FE64;
extern f32 D_0073FE68;
extern f32 D_0073FE70;
extern f32 D_0073FE74;
extern f32 D_0073FE78;
extern u8 D_0073FE7C;
extern u8 D_0073FE7D;
extern u8 D_0073FE7E;

/* matching device: EE floating-point rounding */
static inline s32 rounded(f32 value)
{
    s32 word;
    __asm__("cvt.w.s $f1,%1\n\tmfc1 %0,$f1" : "=r"(word) : "f"(value) : "$f1");
    return word;
}

void func_0029DAF0(void)
{

    if (D_006925C8.initialized == 0) {
        D_0073FE70 = 1.0f;
        D_0073FE78 = 0.2f;
        D_0073FE7C = 1;
        D_0073FE7D = 1;
        func_0038C44C(D_006925D4, -1.0f, 0.5f, 0.02f);
        D_006925C8.initialized = 1U;
        D_0073FE7E = 0;
    }
    func_0028419C();
    if (rounded(D_0073FE70 * 1000.0f) == 0) {
        D_0073FE7E = 1;
        func_0027F7FC(func_00281994(func_00281870()), 0);
        func_002ABCA0(D_006A3318, 1.0f, 0.08f);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
    } else if (D_0073FE7E != 0) {
        func_0038BE60(&D_006925C8, func_002A0F80);
        D_006925C0 = 0;
    }
    func_00536990(D_006925DC, 0);
    func_00536AF0(D_006925E0, 0);
    func_00536F1C(D_006925E4, 0);
    func_0053A520(D_00692608, D_0073FE70);
    func_0053A288(D_00692604, D_0073FE74);
    func_005399F8(D_00692600, D_0073FE70, D_0073FE70);
    func_00537CAC(D_006925EC, D_0073FE68);
    if (D_0073FE70 > 0.0f) {
        D_0073FE70 -= D_0073FE78;
        D_0073FE7C = 0;
    } else if (D_0073FE70 < 0.0f) {
        D_0073FE70 += D_0073FE78;
        D_0073FE7C = 1;
    }
    D_0073FE78 *= 0.94f;
    if (D_0073FE7D != D_0073FE7C) {
        D_0073FE78 *= 0.56f;
    }
    D_0073FE74 = D_0073FE70;
    {
        __typeof__(D_0073FE7D) value = D_0073FE7C;
        D_0073FE7D = value;
    }
    D_0073FE64 = D_0073FE70;
}
