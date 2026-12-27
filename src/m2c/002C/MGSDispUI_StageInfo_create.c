#include "common.h"
#include "m2c_macros.h"

void *MGSDispUI_show(void *, void *, f32);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006FA078;
extern M2C_UNK D_006FA088;

/* Shows the name of a stage of Mesal Gear Solid for five seconds; called by a level script with the number of the stage. */
void MGSDispUI_StageInfo_create(s32 arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    Octaword_fromText(workspace + 0x20, &D_006FA078);
    Octaword_fromText(workspace, &D_006FA088);
    MGSDispUI_show(workspace + 0x20, workspace, (f32) arg0);
}
