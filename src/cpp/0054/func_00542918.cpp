#include "common.h"

/* Walks the segments of a path camera, samples the active ones at a position and hands the result to the output. The
   camera is active while a segment is; func_002BD378 and func_002BD3D8 announce the two changes for "LuaCamera".
   Names are guesses from func_00542BFC (is the position inside the segment?) and func_00542CC0 (the sampling). */
struct Name {
    s128 low;
    s128 high;
};

/* Bit 0 of a flag word. The byte types keep the retail masks of the test results. */
struct ActiveFlag {
    u32 flags;

    bool test(u32 mask) const { return (flags & mask) != 0; }
    u8 isActive() const { return test(1); }
    u8 isIdle() const { return !(*(const u8 *)&flags & 1); }
    void activate() { flags |= 1; }
    void deactivate() { flags &= ~1; }
};

struct Segment {
    u8 pad0[0xB0];
    s32 mode;
    ActiveFlag state;
    Segment *next;
};

struct Output {
    u8 pad0[0x20];
    s128 position;
    s128 target;
};

struct PathCamera {
    u8 pad0[0x130];
    ActiveFlag state;
    u8 pad134[0x10];
    Segment *segments;
    Output *output;
};

extern "C" {
extern const Name D_006F9090; /* "LuaCamera" */
extern const Name D_006F90B0; /* "LuaCamera" */

s32 func_00542BFC(Segment *, s128 position);
/* matching device: the definition takes float vectors; as 128-bit integers they keep the loop's register copies. */
void func_00542CC0(Segment *, s128 position, s128 *outPosition, s128 *outTarget, bool smooth);
void func_002BD378(Name *, s32);
void func_002BD3D8(Name *, s32);

void func_00542918(PathCamera *self, s128 position) {
    s128 outPosition;
    s128 outTarget;
    bool found = false;

    for (Segment *segment = self->segments; segment; segment = segment->next) {
        bool left;
        if ((left = (!func_00542BFC(segment, position) && segment->state.isActive()))) {
            segment->state.deactivate();
        }
        if (segment->state.isActive()) {
            if (segment->mode == 0) {
                s128 *toPosition = &outPosition;
                s128 *toTarget = &outTarget;
                /* matching device: keeps both addresses in registers, loaded before the other arguments. */
                __asm__("" : "+r"(toPosition), "+r"(toTarget));
                func_00542CC0(segment, position, toPosition, toTarget, false);
            }
            if (self->state.isIdle()) {
                Name name = D_006F9090;
                func_002BD378(&name, 0);
            }
            self->output->position = outPosition;
            self->output->target = outTarget;
            self->state.activate();
            found = true;
        }
    }

    if (!found && self->state.isActive()) {
        Name name = D_006F90B0;
        func_002BD3D8(&name, 0);
        self->state.deactivate();
    }
}
}
