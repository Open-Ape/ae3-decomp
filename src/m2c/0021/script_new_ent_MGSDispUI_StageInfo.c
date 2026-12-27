#include "common.h"
#include "m2c_macros.h"

f32 script_getNumber(s32, s32, const char *, f32);
void MGSDispUI_StageInfo_create(s32);
extern const char D_006E1DE0[];

void script_new_ent_MGSDispUI_StageInfo(s32 arg0) {
    MGSDispUI_StageInfo_create((s32) script_getNumber(arg0, 2, D_006E1DE0, 0.0f));
}
