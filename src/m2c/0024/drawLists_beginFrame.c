#include "common.h"

extern void *D_006AF340 __attribute__((weak));
extern void *operator_new(u32 n);
extern s32 DrawListTable_construct(void *p);
extern void DrawListTable_reset(void *p);

/* Empties all lists for flat drawing at the start of a frame. */
void drawLists_beginFrame(void)
{
    if (D_006AF340 == 0) {
        void *p = operator_new(0x464);
        DrawListTable_construct(p);
        D_006AF340 = p;
    }
    DrawListTable_reset(D_006AF340);
}
