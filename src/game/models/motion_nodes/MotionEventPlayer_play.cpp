/*
 * One function of motion_nodes.cpp that matches only with -fforce-addr: it sends an event of a motion to the function for its
 * kind.
 */
#include "game/models/motion_nodes.h"
#include "name_compare.h"

typedef void (MotionEventPlayer::*PlayEvent)(MotionEvent *event, const MotionProperty *arguments);

struct EventKind {
    u128 name;                  /* 0x00 */
    s32 bit;                    /* 0x10: MotionEventKinds */
    PlayEvent play;             /* 0x14 */
};                              /* 0x20 */

extern "C" {
extern const u128 MotionEventPlayer_SE, MotionEventPlayer_EFFECT;       /* "SE", "EFFECT" */
extern const PlayEvent MotionEventPlayer_atSE, MotionEventPlayer_atEFFECT; /* MotionEventPlayer_playSound and _playEffect */

void MotionEventPlayer_play(MotionEventPlayer *self, MotionEvent *event, const MotionProperty *arguments)
{
    static EventKind table[2] = {
        { MotionEventPlayer_SE, MOTION_EVENT_SOUNDS, MotionEventPlayer_atSE },
        { MotionEventPlayer_EFFECT, MOTION_EVENT_EFFECTS, MotionEventPlayer_atEFFECT },
    };
    for (s32 i = 0; i < 2; ++i) {
        if ((table[i].bit & self->kinds) && sameNameAsm2(table[i].name, event->kind)) {
            (self->*table[i].play)(event, arguments);
            return;
        }
    }
}
}
