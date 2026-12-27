#include "common.h"

struct Entry { u8 pad[0x34]; float scale; u8 gap[0x18]; };
struct State {
    u8 pad[0x144];
    int count;
    Entry *p;
    int index;
    u8 gap[3];
    u8 flag;
};

/* Passes on to the next motion in the queue and slows the old one down for the blending; returns 0 if none waits. */
extern "C" int MotionPlayer_startNext(State *self)
{
    int i = self->index;
    Entry *p = self->p;
    int result = 0;
    if (i < self->count) {
        self->p = p + 1;
        self->index = i + 1;
        p->scale *= 0.7f;
        self->flag = true;
        result = 1;
    }
    return result;
}
