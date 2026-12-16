#include "common.h"
typedef struct { void (*callback)(void); u8 initialized; } Task;
typedef struct { u8 pad[8]; f32 start, unused, end; } Gauge;

void func_0028419C(void);
void func_0038BE60(Task *, void (*)(void));
void func_0038C44C(s32, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536AF0();
void func_00536F1C(s32, u8);
void func_00537CAC(s32, f32);
void func_005399F8(s32, f32, f32);
void func_0053A288(s32, f32);
void func_0053A520(s32, f32);
void func_0029FFB0();                               /* static */
extern Task D_006925C8;
extern s32 D_006925D4;
extern Gauge *D_006925DC;
extern s32 D_006925E0;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern s32 D_00692600;
extern s32 D_00692604;
extern s32 D_00692608;
extern f32 D_0073FE64;
extern f32 D_0073FE68;
extern f32 D_0073FE70;
extern f32 D_0073FE74;
extern f32 D_0073FE80;
extern u8 D_0073FE84;
extern u8 D_0073FE85;

/* matching device: EE floating-point rounding */
static inline s32 rounded(f32 value)
{
    s32 word;
    __asm__("cvt.w.s $f1,%1\n\tmfc1 %0,$f1" : "=r"(word) : "f"(value) : "$f1");
    return word;
}

void func_0029DD88(void)
{

    if (D_006925C8.initialized == 0) {
        D_0073FE70 = 1.0f;
        D_0073FE80 = 0.2f;
        D_0073FE84 = 1;
        D_0073FE85 = 1;
        func_0038C44C(D_006925D4, -1.0f, 0.5f, 0.02f);
        D_006925C8.initialized = 1U;
    }
    func_0028419C();
    if (rounded(D_0073FE70 * 1000.0f) == 0) {
        func_0038BE60(&D_006925C8, func_0029FFB0);
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_00536AF0(D_006925E0, 0);
    func_0053A520(D_00692608, D_0073FE70);
    func_0053A288(D_00692604, D_0073FE74);
    func_005399F8(D_00692600, D_0073FE70, D_0073FE70);
    func_00537CAC(D_006925EC, D_0073FE68);
    if (D_0073FE70 > 0.0f) {
        D_0073FE70 -= D_0073FE80;
        D_0073FE84 = 0;
    } else if (D_0073FE70 < 0.0f) {
        D_0073FE70 += D_0073FE80;
        D_0073FE84 = 1;
    }
    D_0073FE80 *= 0.94f;
    if (D_0073FE85 != D_0073FE84) {
        D_0073FE80 *= 0.56f;
    }
    D_0073FE74 = D_0073FE70;
    int value = D_0073FE84;
    D_0073FE85 = value;
    D_0073FE64 = D_0073FE70;
}
