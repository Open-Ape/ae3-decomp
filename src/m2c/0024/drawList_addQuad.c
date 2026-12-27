#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);
M2C_UNK DrawList_drawQuad(void *, s32);
M2C_UNK DrawListTable_construct(void *);
extern void *D_006AF340;

/* Draws a flat quad with four corners through one of the lists; its texture has to be announced before. */
void drawList_addQuad(s32 arg0, s32 arg1) {
    void *temp_v0;

    if (D_006AF340 == NULL) {
        temp_v0 = operator_new(0x464);
        DrawListTable_construct(temp_v0);
        D_006AF340 = temp_v0;
    }
    DrawList_drawQuad(D_006AF340 + (arg0 << 5), arg1);
}
