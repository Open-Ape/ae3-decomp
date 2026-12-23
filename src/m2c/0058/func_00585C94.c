#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void func_0033E2AC(void *, s32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_00349B50();
s32 func_00350FA8(s32, s32);
s32 func_00351218(void *);
void func_00355A50(void *, s128, f32);
f32 func_0044C3A8(s128);
u128 func_0047DACC(u128, f32);
typedef struct {
    s32 a, b;
} State;
extern const State D_0070A9D8;
extern M2C_UNK D_0070A9E0;
extern M2C_UNK D_0070A9F0;
f32 func_003317FC(f32);
typedef f32 (*Curve)(f32);

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
s32 func_00585C94(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    /* matching device: keep minimum in $f0 across its uses. */
    register f32 minimum asm("$f0");
    f32 length;
    f32 time;
    s128 vector;
    void *owner;
    void *state;

    state = M2C_FIELD(arg0, void **, 0x2C);
    owner = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(state, s32 *, 0xD4) = (s32)(M2C_FIELD(state, s32 *, 0xD4) - 1);
    if (func_00343800(owner) == 0) {
        func_0033E2AC(owner, 3);
    } else {
        M2C_FIELD(owner, s32 *, 0x84C) = 3;
    }
    time = M2C_FIELD(arg0, f32 *, 0x3C);
    minimum = EE_fminn(0.0f, time);
    /* matching device: keep the minimum in the result register through the store. */
    __asm__("" : "+f"(minimum));
    M2C_FIELD(arg0, f32 *, 0x58) = minimum;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32)M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(arg0, s32 *, 0x80) = (s32)M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x5C) = time;
    {
        /* matching device: keep the store value in t7 until the address is ready. */
        register __typeof__(M2C_FIELD(arg0, Curve *, 0x60)) value asm("t7") = &func_003317FC;
        __asm__("" : "+r"(value));
        M2C_FIELD(arg0, Curve *, 0x60) = value;
    }
    M2C_FIELD(arg0, f32 *, 0x64) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x68) = 0.0f;
    func_00355A50(owner + 0xE0, M2C_FIELD(arg0, s128 *, 0x70), 10.471973f);
    func_00350FA8((s32)sp, (s32)&D_0070A9E0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(owner), sp, M2C_FIELD(arg0, s32 *, 0x80) + 4, 1.0f),
                        void **, 0x140),
              s32 *, 0x40) = 1;
    if (func_00343800(owner) != 0) {
        vector = func_0047DACC(0, 0.0f);
        M2C_FIELD(owner, s128 *, 0x210) = vector;
        M2C_FIELD(owner, s128 *, 0x230) = vector;
        M2C_FIELD(owner, f32 *, 0x204) = 0.0f;
        M2C_FIELD(owner, s128 *, 0x220) = vector;
        M2C_FIELD(owner, f32 *, 0x200) = 0.0f;
        length = func_0044C3A8(0);
        M2C_FIELD(owner, f32 *, 0x240) = 0.0f;
        M2C_FIELD(owner, f32 *, 0x250) = length;
        M2C_FIELD(owner, f32 *, 0x24C) = length;
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        M2C_FIELD(owner, f32 *, 0x254) = length;
        M2C_FIELD(owner, f32 *, 0x244) = 0.0f;
    }
    func_00349B50(owner + 0x3D0, &D_0070A9F0);
    func_00345520(owner, -312.0f);
    M2C_FIELD(arg0, State *, 0x30) = D_0070A9D8;
    return func_00351218(arg0);
}
