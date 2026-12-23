/* matching device: -fno-schedule-insns -fno-optimize-sibling-calls preserves the copy order and final call. */
#include "common.h"
#include "m2c_macros.h"

typedef struct S S;
typedef struct { s32 a, b; } Pair;


void *func_0031B15C(void *);
void func_0033CBF0(void *, s32);
void *func_00344D90(void *);
void func_00344FF8(void *, s32);
void func_00345520(void *, f32);
s32 func_00351218(S *);
void func_003555C4(void *);
/* matching device: pass the zero vector as a quadword to avoid the EE vector constant error. */
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
void func_005AED30(S *);
extern const Pair D_00711130;

s32 func_005AEA00(S *task)
{
    f32 y;
    f32 speed = 0.0f;
    u128 vector;
    u8 *owner = M2C_FIELD(task, u8 **, 0x20);

    M2C_FIELD(owner, s32 *, 0x48C) = 0x1376;
    M2C_FIELD(owner, s32 *, 0x840) = 0x13;
    func_005AED30(task);
    M2C_FIELD(owner, s32 *, 0x334) = 0;
    M2C_FIELD(owner, s32 *, 0x338) = 0;
    M2C_FIELD(owner, s32 *, 0x33C) = 0;
    M2C_FIELD(owner, s32 *, 0x340) = 0;
    func_003555C4(owner + 0x10);
    vector = func_0047DACC(0, 0.0f);
    M2C_FIELD(owner, u128 *, 0x220) = vector;
    M2C_FIELD(owner, u128 *, 0x210) = vector;
    M2C_FIELD(owner, u128 *, 0x230) = vector;
    M2C_FIELD(owner, f32 *, 0x204) = 0.0f;
    M2C_FIELD(owner, f32 *, 0x200) = 0.0f;
    y = func_0044C3A8(0);
    M2C_FIELD(owner, f32 *, 0x250) = y;
    M2C_FIELD(owner, f32 *, 0x24C) = y;
    M2C_FIELD(owner, f32 *, 0x254) = y;
    M2C_FIELD(owner, f32 *, 0x244) = 0.0f;
    M2C_FIELD(owner, f32 *, 0x240) = 0.0f;
    func_00344FF8(owner, 0);
    __asm__("" : "+f"(speed)); /* matching device: retain the magnitude in f20 through the call. */
    func_00345520(owner, speed * -78.0f);
    func_0031B15C(M2C_FIELD(func_00344D90(owner), void **, 8));
    func_0033CBF0(owner, 5);

    /* matching device: load both words before reusing the pair address register. */
    register const Pair *pair asm("t6") = &D_00711130;
    s32 first = D_00711130.a;
    s32 second = pair->b;
    M2C_FIELD(task, Pair *, 0x2C).a = first;
    M2C_FIELD(task, Pair *, 0x2C).b = second;
    return func_00351218(task);
}
