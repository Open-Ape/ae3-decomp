// MotionPlayer_queueMotion: pushes a clip on a player's four-entry stack and starts it: the position begins at the low or the high
// end of the clip's range depending on the sign of its rate, and the blend time is scaled by D_0069700C.
// Names are inferred.
#include "common.h"

struct Name { s128 a, b; };
struct Range {
    f32 lo, hi;
    f32 rate;
    s32 key;
};
struct Clip {
    Name name;
    Range range;
};
struct Track {
    Clip clip;
    f32 position;
    f32 scale;
    s32 left, total;
    s32 enabled;
    u8 pad44[0xC];
};
struct Player {
    Track track[4];
    Track *current;
    s32 top;
    u8 pad148[9];
    u8 active;
};

extern "C" {
extern f32 D_0069700C;
#ifdef VERSION_SCPS_15096
extern f32 D_00697008;
extern const f32 secondsPerFrame;
#endif
void MotionPlayer_fitToMotion(Player *, Track *) throw();
}

/* pmaxw on two ints and the low word of the result (sll x,x,0), as in src/cpp/0036/sound_getVolumeAt.cpp: no C form gives
   these instructions */
static inline s128 PMaxW(s32 a, s32 b) { s128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 GetXi(s128 v) { s32 i; __asm__("sll %0,%1,0" : "=r"(i) : "r"(v)); return i; }

extern "C" Player *MotionPlayer_queueMotion(Player *self, const Clip *clip, s32 time, f32 scale)
{
    const Range *range = &clip->range;
    if (self->top < 0) time = 0;
    if (self->top < 3) {
        s32 next = self->top + 1;
        self->top = next;
        Track *track = &self->track[next];
        track->clip = *clip;
        f32 sign = 0.0f <= clip->range.rate ? 1.0f : -1.0f;
        f32 *position = &track->position;
        *position = 0.0f < sign ? range->lo : range->hi;
        track->scale = scale;
        f32 blend = time;
#ifdef VERSION_SCPS_15096
        const f32 *unit = &secondsPerFrame;
        /* matching device: store the scale before the address of the constant is formed. */
        asm("" : "+r"(unit) : "m"(track->scale));
        s32 frames = (s32)(blend * D_00697008 * *unit);
        track->total = track->left = frames;
#else
        f32 rate;
        /* matching device: the load is written out so that it can name the scale as an input, which keeps it after
           the scale's store. */
        __asm__("lwc1 %0,%1" : "=f"(rate) : "m"(D_0069700C), "m"(track->scale));
        time = (s32)(blend * rate);
        time = GetXi(PMaxW(time, 0));
        track->total = track->left = time;
#endif
        track->enabled = 0;
        MotionPlayer_fitToMotion(self, track);
        self->current = track;
        self->active = 1;
    }
    return self;
}

#ifdef VERSION_SCPS_15096
/* Defined here because it stands behind the other numbers of the function in the game. */
extern "C" const f32 secondsPerFrame = 1.0f / 59.94f;
#endif
