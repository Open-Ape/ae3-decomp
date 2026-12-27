#include "common.h"
#include "m2c_macros.h"

M2C_UNK atexit(void (*)());
void mgsStage_destructAlertTaskAtExit();
extern M2C_UNK MGSAlertTask_vtable;
extern s8 D_00741820;
extern M2C_UNK *D_00741828;

/* Gives the frame process that runs the alarm; it is added to the area only in Mesal Gear Solid. */
M2C_UNK **mgsStage_getAlertTask(void) {
    if (D_00741820 == 0) {
        D_00741828 = &MGSAlertTask_vtable;
        D_00741820 = 1;
        atexit(mgsStage_destructAlertTaskAtExit);
    }
    return &D_00741828;
}
