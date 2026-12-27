#include "common.h"
#include "m2c_macros.h"
#include "game/types.h"
void FortuneDate_construct();
void CursorGrid_construct();
M2C_UNK YesNoMenu_construct();
void TaskList_construct_base(void *);
void GameLayoutSet_construct();
void *FortuneSynastry_addTask(void *, s32, MethodPointer, s32);
extern M2C_UNK FortuneSynastry_vtable;
extern MethodPointer FortuneSynastry_StepCallback;
extern M2C_UNK D_006DD098;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* Prepares the menu that compares two persons and starts its task; called when that fortune is chosen in the title. */
void FortuneSynastry_construct(void *arg0) {
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    void *var_s0;
    void *var_s0_2;
    void *var_s2_2;

    var_s0 = arg0 + 0x77C;
    var_s2 = 1;
    TaskList_construct_base(arg0);
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &FortuneSynastry_vtable;
    GameLayoutSet_construct(arg0 + 0x23C);
    M2C_FIELD(arg0, s32 *, 0x750) = 0;
    FortuneDate_construct(arg0 + 0x75C);
    do {
        var_s2 -= 1;
        CursorGrid_construct(var_s0);
        var_s0 += 0x1C;
    } while (var_s2 != -1);
    var_s2_2 = arg0 + 0x7B4;
    var_s4 = 1;
    do {
        var_s0_2 = var_s2_2;
        var_s3 = 4;
loop_4:
        var_s3 -= 1;
        CursorGrid_construct(var_s0_2);
        var_s0_2 += 0x1C;
        if (var_s3 != -1) {
            goto loop_4;
        }
        var_s4 -= 1;
        var_s2_2 += 0x8C;
    } while (var_s4 != var_s3);
    YesNoMenu_construct(arg0 + 0x990);
    FortuneSynastry_addTask(arg0, (s32)&D_006DD098, FortuneSynastry_StepCallback, 0x10);
}
