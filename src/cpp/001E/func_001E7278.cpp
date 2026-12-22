#include "common.h"

/* Iterator over a vector of handles, compared through references as in the C++ library. */
struct Iterator {
    s32 *p;
    Iterator() : p(0) {}
    Iterator(s32 *const &q) : p(q) {}
    s32 &operator*() const { return *p; }
    Iterator operator++(int) { return Iterator(p++); }
    s32 *const &base() const { return p; }
};
static inline bool operator!=(const Iterator &a, const Iterator &b) { return a.base() != b.base(); }
struct Vector {
    s32 *first, *last, *limit;
    Iterator begin() { return Iterator(first); }
    Iterator end() { return Iterator(last); }
};
struct Track {
    u8 pad[0x14];
    s32 state;
    u8 pad18[0x21 - 0x18];
    bool repeat;
#ifdef VERSION_SCPS_15096
    u8 pad22[0x144 - 0x22];
#else
    u8 pad22[0xE0 - 0x22];
    s32 frame;
    u8 padE4[0x144 - 0xE4];
#endif
    s32 mode;
    u8 pad148[0x1C0 - 0x148];
    Vector first, second;
    u8 pad1D8[0x244 - 0x1D8];
    s32 count;
    u8 pad248[0x270 - 0x248];
    bool dirty;
    u8 pad271[0x28C - 0x271];
#ifdef VERSION_SCPS_15096
    s32 steps;
#else
    s32 steps, total;
#endif
};
struct State { u8 pad[0x18]; Track *track; };
extern "C" {
void func_001E7088(State *);
void func_001E7578(State *);
void func_001E71D0(State *);
void func_001E23BC(s32);
void func_004CB9B4(Track *);
void func_001E5DBC(State *, s32);
}

/* Advances the frame counters, runs the due steps, then updates every handle of both lists. */
extern "C" void func_001E7278(State *self)
{
    Track *track = self->track;
    s32 steps = track->steps;
    track->count++;
#ifdef VERSION_SCPS_15096
    /* matching device: keep the receiver in the argument register through the first mode load. */
    s32 mode = ((volatile Track *)track)->mode;
    register State *arg asm("a0") = self;
    asm("" : "+r"(arg) : : "memory");
    self = arg;
    if (mode == 1 || mode == 3) {
#else
    track->frame++;
    track->total++;
    if (track->mode == 1 || track->mode == 3) {
#endif
        if (!track->repeat) {
            func_001E7088(self);
        } else {
            for (s32 i = 0; i < steps; i++) {
                func_001E7088(self);
                if (self->track->dirty) {
                    func_001E7578(self);
                    self->track->dirty = false;
                }
            }
        }
#ifdef VERSION_SCPS_15096
    } else if (track->mode == 2) {
#else
    } else if (track->mode == 2 || track->mode == 4) {
#endif
        if (track->state != 2) {
            for (s32 i = 0; i < steps; i++)
                func_001E71D0(self);
        }
    }
    Iterator i;
    for (i = self->track->first.begin(); i != self->track->first.end(); i++)
        func_001E23BC(*i);
    Iterator j;
    for (j = self->track->second.begin(); j != self->track->second.end(); j++)
        func_001E23BC(*j);
#ifdef VERSION_SCPS_15096
    func_004CB9B4(self->track);
#else
    if (self->track->frame < 60)
        func_004CB9B4(self->track);
#endif
    func_001E5DBC(self, 0);
    if (self->track->dirty) {
        func_001E7578(self);
        self->track->dirty = false;
    }
}
