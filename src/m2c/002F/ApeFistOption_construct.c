#include "common.h"
#include "m2c_macros.h"
#include "game/types.h"
void CursorGrid_construct();
void TextMenu_construct();
void TaskList_construct_base(void *);
void GameLayoutSet_construct();
void *ApeFistOption_addTask(void *, s32, MethodPointer, s32);
extern M2C_UNK ApeFistOption_vtable;
extern MethodPointer ApeFistOption_StepCallback;
extern M2C_UNK D_00702C20;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* Creates the option screen of Ape Fist with three rows of choices and starts its main task. */
void ApeFistOption_construct(void *arg0) {
    s32 *var_t5;
    s32 *var_t6;
    s32 var_a7;
    void *var_s0;
    s32 var_s2;
    s32 var_t4;

    var_s0 = arg0 + 0x830;
    TaskList_construct_base(arg0);
    var_s2 = 2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ApeFistOption_vtable;
    GameLayoutSet_construct(arg0 + 0x238);
    M2C_FIELD(arg0, s32 *, 0x760) = 0;
    TextMenu_construct(arg0 + 0x770);
    do {
        var_s2 -= 1;
        CursorGrid_construct(var_s0);
        var_s0 += 0x1C;
    } while (var_s2 != -1);
    var_t5 = arg0 + 0x884;
    var_a7 = 2;
    do {
        var_t6 = var_t5;
        var_t4 = 2;
loop_4:
        *var_t6 = 0;
        var_t4 -= 1;
        var_t6++;
        if (var_t4 != -1) {
            goto loop_4;
        }
        var_a7 -= 1;
        var_t5 += 3;
    } while (var_a7 != var_t4);
    ApeFistOption_addTask(arg0, (s32)&D_00702C20, ApeFistOption_StepCallback, 0x10);
}
