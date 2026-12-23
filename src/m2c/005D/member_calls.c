#include "common.h"

typedef struct Member Member;
struct Member { void (**vtable)(Member *, int); };
typedef struct { u8 pad[0x14]; u8 *object; } Owner;

static inline void dispatch(Owner *owner, unsigned offset, int value) {
    Member *member = (Member *)(owner->object + offset);
    member->vtable[0](member, value);
}

void VBeginShaking_onPreDraw(Owner *owner) { dispatch(owner, 0x58, 0); }
void VFalling_006B4EA0_onPreDraw(Owner *owner) { dispatch(owner, 0x58, 1); }
void VIdleState_006B5E68_onPreDraw(Owner *owner) { dispatch(owner, 0xF74, 0); }
void VInrangeButNotAcute_onPreDraw(Owner *owner) { dispatch(owner, 0xF74, 0); }
void VWaitingForTouchState_006B6B10_onFirstUpdate(Owner *owner) { dispatch(owner, 0x284, 0); }
