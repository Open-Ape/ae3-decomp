#include "common.h"
#include "m2c_macros.h"

M2C_UNK textFiles_add();
M2C_UNK Octaword_fromText();
void *operator_new();
M2C_UNK MGSPause_construct();
extern void *D_00693D24;
extern M2C_UNK D_006FD850;

/* Makes the pause menu for a stage of Mesal Gear Solid, in place of that of the main game, and loads the texts of the
 * hint calls. */
void mgsPause_create(void) {
    u8 sp[0x20];
    void *temp_v0;

    temp_v0 = operator_new(0x20);
    MGSPause_construct(temp_v0);
    D_00693D24 = temp_v0;
    Octaword_fromText(sp, &D_006FD850);
    textFiles_add(sp, 0, 0);
}
