#include "common.h"

/* The 16-byte stride and frame counter at offset 8 suggest a track record. */
typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void Layout_setPictureFrame(void *, int, float);
extern void Layout_setPictureFlags(void *, int, int);

/* Shows the two difficulties with the light effect on the selected one while the player decides. */
void mgsTitleMenu_drawDifficulties(void *ui, Track *tracks, s32 active)
{
    int i;
    for (i = 0; i < 2; ++i) {
        unsigned offset = i << 4;
        Track *t = (Track *)(offset + (u32)tracks);
        Layout_setPictureFlags(ui, t->id, 8);
        /* matching device: keep the byte offset across the first call for the inactive track. */
        asm("" : "+r"(offset) : "r"(t));
        if (i == active) {
            int last = 15;
            Layout_setPictureFrame(ui, t[2].id, (float)t[2].frame);
            if (++t[2].frame > last)
                t[2].frame = last;
            Layout_setPictureFlags(ui, t[2].id, 8);
        } else {
            ((Track *)((u8 *)tracks + offset))[2].frame = 0;
        }
    }
}
