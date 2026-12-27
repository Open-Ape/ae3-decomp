#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
M2C_UNK TrapShadow_construct(void *, void *);
void *_Znwj(u32);
extern M2C_UNK D_00719FF8;

/* Gives the model the shadow with this name, unless it has one already. */
void EntityModel_addShadow(void **arg0, void *arg1) {
    s128 workspace[6];

    void *temp_s1;
    void *temp_v0;

    workspace[0] = M2C_FIELD(arg1, s128 *, 0);
    workspace[1] = M2C_FIELD(arg1, s128 *, 0x10);
    if (M2C_FIELD(*arg0, s32 *, 0x1B4) == 0) {
        Octaword_fromText(&workspace[4], &D_00719FF8);
        temp_s1 = *arg0;
        workspace[2] = workspace[0];
        workspace[3] = workspace[1];
        temp_v0 = _Znwj(0x30);
        TrapShadow_construct(temp_v0, &workspace[2]);
        M2C_FIELD(temp_s1, void **, 0x1B4) = temp_v0;
    }
}
