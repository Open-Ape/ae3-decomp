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
/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif
/* The text panel that src/vu0/004C/func_004CAF28.cpp builds, as far as it is used here. */
struct Track {
    u8 pad[0x14];
    s32 state;
    u8 pad18[0x21 - 0x18];
    bool repeat;
    u8 pad22[0xA0 - 0x22];
#ifndef VERSION_SCPS_15096
    s32 fA0, fA4, fA8; /* not in the Japanese version */
#endif
    u8 padAC[0xE0 - 0xAC];
#ifndef VERSION_SCPS_15096
    s32 frame;         /* not in the Japanese version */
#endif
    u8 padE4[0xF0 - 0xE4];
    Color fF0, fF4;
    u8 padF8[0x124 - 0xF8];
    Color f124;
    u8 pad128[0x144 - 0x128];
    s32 mode;
    u8 pad148[0x1C0 - 0x148];
    Vector first, second;
    u8 pad1D8[0x244 - 0x1D8];
    s32 count;
    u8 pad248[0x270 - 0x248];
    bool dirty;
    u8 pad271[0x28C - 0x271];
    s32 steps;
#ifndef VERSION_SCPS_15096
    s32 total;         /* not in the Japanese version */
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

/* Is the text a plain row of character codes, without commands? The Japanese version does not know mode 4. */
#ifdef VERSION_SCPS_15096
#define IS_PLAIN(mode) ((mode) == 2)
#else
#define IS_PLAIN(mode) ((mode) == 2 || (mode) == 4)
#endif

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
#else
    track->frame++;
    track->total++;
    s32 mode = track->mode;
#endif
    if (mode == 1 || mode == 3) {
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
    } else if (IS_PLAIN(track->mode)) {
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
