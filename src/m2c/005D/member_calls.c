#include "common.h"

typedef struct Member Member;
struct Member { void (**vtable)(Member *, int); };
typedef struct { u8 pad[0x14]; u8 *object; } Owner;

static inline void dispatch(Owner *owner, unsigned offset, int value) {
    Member *member = (Member *)(owner->object + offset);
    member->vtable[0](member, value);
}

void VBeginShaking_onPreDraw(Owner *owner) { dispatch(owner, 0x58, 0); }
/* Keeps the switch of the object on while it falls, so that others can react to it. */
void Dropable_VFalling_onPreDraw(Owner *owner) { dispatch(owner, 0x58, 1); }
/* Keeps the trigger of the range camera off in every frame in which its camera is not used. */
void RangeCamera_VIdleState_onPreDraw(Owner *owner) { dispatch(owner, 0xF74, 0); }
void VInrangeButNotAcute_onPreDraw(Owner *owner) { dispatch(owner, 0xF74, 0); }
/* Switches the trigger of the rope off when it starts to wait for the player. */
void Rope_VWaitingForTouchState_onFirstUpdate(Owner *owner) { dispatch(owner, 0x284, 0); }
