#include "common.h"
#include "motion_time.h"

/* Layouts inferred from the loads and from the text that is printed: the time and the end of a motion, a mark while
   it is blended with the one before, and its name, which is the first member. */
typedef struct {
    char name[0x20];
    f32 start, end, rate;
    s32 key;
    f32 time, scale;
    s32 left, total;
} Motion;
typedef struct {
    u8 pad[0x148];
    Motion *motion;
} Node;
typedef struct {
    u8 pad[8];
    Node *node;
} Handle;

void *func_0015BDE0(void);
void *func_0015BA58(void *, s32);
void func_0015BE30(void *, const char *, ...);
extern const char D_007092C8[], D_007092D0[], D_007092D8[], D_007092F8[];

/* Prints the frame that a motion has reached, its last frame, the mark and the name. */
void func_0031BC90(Handle *self)
{
    void *out = func_0015BA58(func_0015BDE0(), 2);
    Motion *motion = self->node->motion;
    s32 blend = motion->total;
    double end = motion->end * D_00697008;
    double time = motionFrames(motion->time);
    func_0015BE30(out, D_007092D8, time, end, blend > 0 ? D_007092C8 : D_007092D0, motion);
    if (blend > 0)
        func_0015BE30(out, D_007092F8, blend);
}
