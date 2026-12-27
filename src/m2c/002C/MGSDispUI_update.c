#include "common.h"

/* The slot, frame and phase fields are inferred from the UI calls and the two limits. */
typedef struct Task {
    u8 pad0[8];
    struct Task *next;
    u8 padC[4];
    u32 flags;
    u8 pad14[12];
    s32 slot;
    s32 frame;
    void *group;
    f32 remaining;
    s32 firstLimit, lastLimit;
    s32 phase;
} Task;

void Layout_setPictureFlags(void *, s32, u32);
void Layout_setPictureOpacityFrame(void *, s32, f32);
extern f32 game_pictureTime;

/* matching device: expand the same frame update at both phase transitions. */
static inline s32 advance(Task *task, void *group, s32 limit)
{
    Layout_setPictureFlags(group, task->slot, 8);
    Layout_setPictureOpacityFrame(group, task->slot, (f32)task->frame);
    /* matching device: reuse t7 for the next frame and the clamp result. */
    register s32 done asm("t7") = task->frame + 1;
    task->frame = done;
    done = limit < done;
    if (done) {
        task->frame = limit;
        done = 1;
    } else {
        /* matching device: retain the explicit clear in the branch delay slot. */
        asm("" : "+r"(done));
        done = 0;
    }
    return done;
}

/* Fades a picture in, keeps it for the given seconds, plays the last frames and then marks itself for removal. */
void MGSDispUI_update(Task *task)
{
    switch (task->phase) {
    case 0:
        if (advance(task, task->group, task->firstLimit)) {
            task->phase++;
        }
        /* fall through */
    case 1:
        Layout_setPictureFlags(task->group, task->slot, 8);
        task->remaining -= game_pictureTime;
        if (task->remaining <= 0.0f) {
            task->phase++;
        }
        break;
    case 2:
        if (advance(task, task->group, task->lastLimit)) {
            Task *next = task->next;
            task->flags |= 6;
            while (next != NULL) {
                next->flags |= 6;
                next = next->next;
            }
        }
        break;
    }
}
