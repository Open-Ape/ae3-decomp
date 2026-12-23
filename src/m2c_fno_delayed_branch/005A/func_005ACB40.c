/* matching device: -Os -G0 -fno-delayed-branch preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void func_00332428();
void func_0033E304();
void func_00344760();
void func_00344798();
void *func_00344DA0(void *);
s32 func_00351218();
void func_003817D0();
extern void **D_00697CF0;
extern s128 D_00710DD0;
extern const Pair D_00710E38;
extern const Pair D_00710E40;

s32 func_005ACB40(void *arg0) {
    s32 temp_v0;
    s32 var_t6;
    s32 var_t7;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x5836;
    func_00344798(temp_s0);
    func_00332428(temp_s0 + 0x2E8, 0);
    temp_v0 = M2C_FIELD(*D_00697CF0, s32 (**)(void **, s128), 8)(D_00697CF0, D_00710DD0);
    M2C_FIELD(arg0, s32 *, 0x34) = temp_v0;
    func_003817D0(temp_v0);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    func_00344760(temp_s0);
    func_0033E304(temp_s0);
    func_00344DA0(temp_s0);
    if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
        var_t7 = D_00710E38.a;
        var_t6 = D_00710E38.b;
    } else {
        /* matching device: preserve address of the selected pair. */
        register const Pair *pair asm("t4") = &D_00710E40;
        /* matching device: constrain the lifetime of pair. */
        __asm__("" : "+r"(pair));
        var_t7 = D_00710E40.a;
        /* matching device: preserve the neighboring load and store order. */
        __asm__("" : "+r"(var_t7));
        var_t6 = pair->b;
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = var_t7;
    M2C_FIELD(arg0, s32 *, 0x30) = var_t6;
    return func_00351218(arg0);
}
