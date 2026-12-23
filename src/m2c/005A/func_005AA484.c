#include "common.h"
#include "m2c_macros.h"

/* The state is copied as a pair of words. The two curve slots hold easing functions. */
typedef struct { s32 first, second; } State;
typedef f32 (*Ease)(f32);
extern const State D_00710A08;
extern const char D_00710668[], D_00710748[], D_00710A10[];

void func_0020C0F8(f32, f32, f32, f32);
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
f32 func_003317FC(f32);
void func_00332428(void *, s32);
void *func_00344DA0(void *);
void func_00344EA4(void *, f32);
void func_00345520(void *, f32);
void func_00348C24(s32, s32);
s32 func_003497A8(void *, s32);
void func_00349B2C(void *, const char *);
void func_00349B50(void *, const char *);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
f32 func_0057F64C(f32);

s32 func_005AA484(void *self)
{
    u8 name[0x30] __attribute__((aligned(16)));
    f32 params[4];
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    u8 *sound = body + 0x3D0;

    func_00344EA4(body, 0.0f);
    M2C_FIELD(body, f32 *, 0x144) = 0.0f;
    M2C_FIELD(body, s32 *, 0x48C) = 0x1310;
    M2C_FIELD(body, f32 *, 0x17C) = 0.0f;
    M2C_FIELD(body, f32 *, 0x158) = M2C_FIELD(body, f32 *, 0x154);
    M2C_FIELD(body, f32 *, 0x148) = 0.2f;
    /* matching device: hold the second curve sample in f4 across the first minimum. */
    register f32 sample asm("$f4") = M2C_FIELD(body, f32 *, 0x18C);
    M2C_FIELD(body, f32 *, 0x180) = 0.15f;
    /* matching device: keep the first time in f3. */
    register f32 firstTime asm("$f3");
    /* matching device: finish the first sample copy before clamping its time. */
    __asm__("min.s %0,%1,%2" : "=f"(firstTime) : "f"(0.0f), "f"(0.2f), "m"(M2C_FIELD(body, f32 *, 0x158)));
    M2C_FIELD(body, f32 *, 0x144) = firstTime;
    M2C_FIELD(body, f32 *, 0x190) = sample;
    f32 secondTime;
    /* matching device: keep the sample live until the second minimum. */
    __asm__("min.s %0,%1,%2" : "=f"(secondTime) : "f"(0.0f), "f"(0.15f), "f"(sample));
    M2C_FIELD(body, s128 *, 0x260) = 0;
    M2C_FIELD(body, s32 *, 0x84C) = 0;
    M2C_FIELD(body, f32 *, 0x15C) = 0.0f;
    M2C_FIELD(body, s32 *, 0x840) = 0x1A;
    M2C_FIELD(body, f32 *, 0x17C) = secondTime;
    M2C_FIELD(body, f32 *, 0x170) = 0.0f;
    M2C_FIELD(body, f32 *, 0x178) = 0.0f;
    M2C_FIELD(body, f32 *, 0x174) = 0.0f;
    M2C_FIELD(body, Ease *, 0x14C) = func_003317FC;
    M2C_FIELD(body, f32 *, 0x164) = 0.0f;
    M2C_FIELD(body, f32 *, 0x160) = 0.0f;
    M2C_FIELD(body, f32 *, 0x194) = 0.0f;
    M2C_FIELD(body, Ease *, 0x184) = func_0057F64C;
    func_00345520(body, -234.0f);

    func_0031ADC4(params, 1.0f, 5.0f);
    func_00350F54((s32)name, (s32)D_00710668, params);
    void *model = func_00344DA0(body);
    /* Reuse the body pointer for the embedded effect after the model lookup. */
    body += 0x2E8;
    void *node = func_0031AF8C(model, name, 0, 1.0f);
    M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
    /* matching device: pass the effect address in a0. */
    register u8 *arg asm("a0") = body;
    /* matching device: retain the argument move before the call. */
    __asm__("" : "+r"(arg));
    func_00332428(arg, 9);
    func_00348C24((s32)sound, 4);
    if (M2C_FIELD(self, u8 *, 0x34) != 0) {
        func_0020C0F8(3.0f, 3.0f, 0.5f, 0.0f);
        func_00349B2C(sound, D_00710A10);
        func_003497A8(sound, 0x1C);
    } else {
        func_003497A8(sound, 0x1A);
        func_00349B50(sound, D_00710748);
    }
    M2C_FIELD(self, State *, 0x2C) = D_00710A08;
    return func_00351218(self);
}
