#include "common.h"

void sceDeci2Close(s32 arg0);
typedef struct { s32 unk0; s32 unk4; } S;
extern S D_00742308;

/* Closes the link to the development computer when the remote console ends. */
void CDeci2Connect_onClose(void)
{
    S *p = &D_00742308;
    __asm__("" : "+r"(p)); /* matching device: barrier keeps the full address in a register */
    sceDeci2Close(p->unk4);
}
