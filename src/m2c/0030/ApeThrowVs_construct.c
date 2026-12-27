#include "common.h"
#include "m2c_macros.h"
#include "game/types.h"
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
extern M2C_UNK ApeThrowVs_vtable;
void *ApeThrowVs_addTask(void *, s32, MethodPointer, s32);
extern MethodPointer ApeThrowVs_StepCallback;
extern M2C_UNK D_007045F8;

/* Prepares the versus screen with empty places for four monkeys and their names, and starts its main task. */
void ApeThrowVs_construct(void *arg0) {
    s32 *var_t5_2;
    s32 *var_t6_2;
    /* matching device: keep nextRow in t6 across its uses. */
    register s32 nextRow asm("t6");
    s32 var_a7;
    s32 var_a7_2;
    s32 var_t4;
    s32 var_t4_2;
    /* matching device: keep the outer index distinct from its increment. */
    register s32 row asm("t4");
    s32 column;
    void *var_t5;
    void *var_t6;

    TaskList_construct_base(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ApeThrowVs_vtable;
    GameLayoutSet_construct(arg0 + 0x238);
    var_t5 = arg0 + 0x770;
    var_a7 = 1;
    do {
        var_t6 = var_t5;
        var_t4 = 1;
loop_2:
        var_t4 -= 1;
        M2C_FIELD(var_t6, s16 *, 2) = -1;
        /* matching device: keep the saved value live through this operation. */
        __asm__ volatile("" : : "r"(var_t6));
        M2C_FIELD(var_t6, s16 *, 0) = -1;
        var_t6 += 4;
        if (var_t4 != -1) {
            goto loop_2;
        }
        var_a7 -= 1;
        var_t5 += 8;
    } while (var_a7 != var_t4);
    M2C_FIELD(arg0, s32 *, 0x7A0) = 0;
    var_t5_2 = arg0 + 0x7A4;
    var_a7_2 = 1;
    do {
        var_t6_2 = var_t5_2;
        var_t4_2 = 1;
loop_6:
        var_t4_2 -= 1;
        *var_t6_2 = 0;
        var_t6_2++;
        if (var_t4_2 != -1) {
            goto loop_6;
        }
        var_a7_2 -= 1;
        var_t5_2 += 2;
    } while (var_a7_2 != var_t4_2);
    nextRow = 0;
    /* matching device: preserve the first copy of the loop index. */
    __asm__("" : "+r"(nextRow));
    row = nextRow;
    do {
        column = 0;
loop_10:
        ((s32 *)arg0)[row * 2 + column + 464] = 0;
        column += 1;
        if (column < 2) {
            goto loop_10;
        }
        nextRow = row + 1;

        /* matching device: retain the increment until the loop test. */
        __asm__("" : "+r"(nextRow));
        row = nextRow;
    } while (nextRow < 2);
    ApeThrowVs_addTask(arg0, (s32)&D_007045F8, ApeThrowVs_StepCallback, 0x10);
}
