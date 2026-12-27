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

void *debugConsoles_get(void);
void *DebugConsoles_getConsole(void *, s32);
void Console_print(void *, const char *, ...);
extern const char D_007092C8[], D_007092D0[], D_007092D8[], D_007092F8[];

/* Prints the frame that a motion has reached, its last frame, the mark and the name. */
void MotionLayers_printState(Handle *self)
{
    void *out = DebugConsoles_getConsole(debugConsoles_get(), 2);
    Motion *motion = self->node->motion;
    s32 blend = motion->total;
    double end = motion->end * D_00697008;
    double time = motionFrames(motion->time);
    Console_print(out, D_007092D8, time, end, blend > 0 ? D_007092C8 : D_007092D0, motion);
    if (blend > 0)
        Console_print(out, D_007092F8, blend);
}
