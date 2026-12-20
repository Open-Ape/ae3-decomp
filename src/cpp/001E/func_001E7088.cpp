#include "common.h"

/* Track fields inferred from the three update states and the two bounds checks. */
struct Track {
    u8 pad[12];
    s32 id;
    u32 index;
    s32 state;
    u8 pad18[0xCC - 0x18];
    u32 limit;
    u8 padD0[0x14];
    bool done;
    u8 padE5[0x144 - 0xE5];
    s32 mode;
    u8 pad148[0x232 - 0x148];
    bool repeat;
};
struct Object { u8 pad[0x14]; s32 step; Track *track; };
struct List { s32 *first, *end; };
struct Table { u8 pad[0x14]; List *items; };
extern "C" {
Table *func_003704E8(s32);
void func_001E5CF0(Object *, u32);
bool func_001E68B4(Object *);
void func_001E703C(Object *);
}

extern "C" void func_001E7088(Object *self)
{
    Track *track = self->track;
    switch (track->state) {
    case 0:
        if (track->mode == 1) {
            List *items = func_003704E8(track->id)->items;
            if (track->index < (u32)(items->end - items->first)) {
                func_001E5CF0(self, self->track->index);
                self->track->state = 1;
            } else {
                self->track->state = 2;
            }
        } else if (track->mode == 3) {
            if (track->index < track->limit) {
                func_001E5CF0(self, track->index);
                self->track->state = 1;
            } else {
                track->state = 2;
            }
        }
        break;
    case 1:
        do {
            if (func_001E68B4(self))
                func_001E703C(self);
        } while (self->track->repeat);
        break;
    case 2:
        track->done = true;
        ++self->step;
        break;
    }
}
