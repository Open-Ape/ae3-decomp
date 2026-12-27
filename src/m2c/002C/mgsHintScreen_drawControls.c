#include "common.h"

typedef struct { u8 pad[0x20]; s32 f20; u8 pad2[4]; s32 f28; } S;
void Layout_setPictureFrame(void *, s32, f32);
void Layout_setFlags(void *, s32);

/* Shows the page that explains the controls, which is the first entry of the list, with its blinking return cursor. */
void mgsHintScreen_drawControls(void *o, S *p) {
    int limit = 15;
    Layout_setPictureFrame(o, p->f20, p->f28);
    if (++p->f28 > limit) {
        p->f28 = 0;
    }
    Layout_setFlags(o, 8);
}
