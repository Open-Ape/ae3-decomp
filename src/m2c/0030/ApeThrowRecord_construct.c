#include "common.h"
#include "m2c_macros.h"
void TaskList_construct_base();
void GameLayoutSet_construct();
void *ApeThrowRecord_addTask();
extern M2C_UNK ApeThrowRecord_vtable;
/* matching device: the two-word key is loaded without assuming doubleword alignment. */
extern struct __attribute__((packed)) { s64 value; } ApeThrowRecord_StepCallback;
extern M2C_UNK D_00703E98;

/* Prepares the screen with the five best throws, clears its ten handles for names and starts its main task. */
void ApeThrowRecord_construct(M2C_UNK **arg0) {
    s32 *var_t5;
    s32 *var_t6;
    s32 var_a7;
    s32 var_t4;

    TaskList_construct_base(arg0);
    *arg0 = &ApeThrowRecord_vtable;
    GameLayoutSet_construct((u8 *)arg0 + 0x238);
    var_t5 = (s32 *)((u8 *)arg0 + 0x760);
    var_a7 = 4;
    do {
        var_t6 = var_t5;
        var_t4 = 1;
loop_2:
        *var_t6 = 0;
        var_t4 -= 1;
        var_t6++;
        if (var_t4 != -1) {
            goto loop_2;
        }
        var_a7 -= 1;
        var_t5 += 2;
    } while (var_a7 != var_t4);
    ApeThrowRecord_addTask(arg0, &D_00703E98, ApeThrowRecord_StepCallback.value, 0x10);
}
