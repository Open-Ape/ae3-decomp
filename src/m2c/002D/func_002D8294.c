#include "common.h"

/* The 16-byte stride and frame counter at offset 8 suggest a track record. */
typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void func_0038F028(void *, int, float);
extern void func_0038DA38(void *, int, int);

void func_002D8294(void *ui, Track *tracks, s32 active)
{
    int i;
    for (i = 0; i < 2; ++i) {
        unsigned offset = i << 4;
        Track *t = (Track *)(offset + (u32)tracks);
        func_0038DA38(ui, t->id, 8);
        /* matching device: keep the byte offset across the first call for the inactive track. */
        asm("" : "+r"(offset) : "r"(t));
        if (i == active) {
            int last = 15;
            func_0038F028(ui, t[2].id, (float)t[2].frame);
            if (++t[2].frame > last)
                t[2].frame = last;
            func_0038DA38(ui, t[2].id, 8);
        } else {
            ((Track *)((u8 *)tracks + offset))[2].frame = 0;
        }
    }
}
