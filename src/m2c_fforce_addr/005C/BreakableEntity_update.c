/* matching device: -fforce-addr preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"
unsigned char func_00207F84(void);
void func_00377EE8();
void EntityStateMachine_update();
void func_0037A450(void *, f32, f32);
void Timer_advance(void *, f32);
void func_00383BEC();
void func_005C2F40();
void func_005C3020();

void BreakableEntity_update(void *arg0) {
    f32 var_f20;
    s32 temp_t7;
    s32 temp_v0;
    u8 var_t6;
    void *var_s0;

    var_s0 = arg0;
    temp_v0 = func_00207F84();
    var_t6 = 1;
    if (M2C_FIELD(var_s0, u8 *, 0xA78) == 0) {
        var_t6 = M2C_FIELD(var_s0, u8 *, 0x694);
    }
    if (var_t6 == 0) {
        if (temp_v0 != 0) {
            goto block_4;
        }
    } else {
block_4:
        var_f20 = 1.0f;
        Timer_advance(var_s0 + 0x9C0, var_f20);
        func_0037A450(var_s0 + 0x9D0, M2C_FIELD(var_s0, f32 *, 0x9C0), M2C_FIELD(var_s0, f32 *, 0x370));
        Timer_advance(var_s0 + 0x610, var_f20);
        EntityStateMachine_update(M2C_FIELD(var_s0, s32 *, 0x4C0));
        EntityStateMachine_update(M2C_FIELD(var_s0, s32 *, 0x5C0));
        func_00377EE8(var_s0 + 0xA0);
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x9E0);
        if (temp_t7 != 0) {
            func_00383BEC(temp_t7);
        }
        typedef struct { s128 row[4]; } Matrix;
        Matrix copy;
        Matrix *src = (Matrix *)(var_s0 + 0x6C0);
        Matrix *dst = (Matrix *)(var_s0 + 0x9F0);
        copy = *src;
        *dst = copy;
    }
    func_005C2F40(var_s0);
    func_005C3020(var_s0);
}
