#include "common.h"
#include "m2c_macros.h"

/* Pair layout and request fields inferred from the mode dispatch. */
typedef struct { s32 first, second; } Pair;
typedef struct { s32 kind; f32 scale; s32 value; } Request;
extern const Pair D_00712B40, D_00712BA8, D_00712BB0, D_00712BB8;
s32 PlayerState_updateAll(void *);
s32 PlayerBody_isInAir(void *);
f32 PlayerBody_getMotionLength(void *);
s32 playerState_createFromInput(void *, Request *);
void CatchAction_drawBlur(u8 *, u8);
void *PlayerDummy_create(void);

/* Uses the approach result to continue, restart, enter a strike, go directly to success or failure, or leave the action. */
s32 CatchAction_stepUpdateApproach(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    s32 mode = M2C_FIELD(*(void **)self, s32 (**)(void *), 0x18)(self);
    if (mode == 1) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712B40;
        return PlayerState_updateAll(self);
    } else if (mode == 2) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BA8;
        return PlayerState_updateAll(self);
    } else if (mode == 3) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BB0;
        return PlayerState_updateAll(self);
    } else if (mode == 4) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BB8;
        return PlayerState_updateAll(self);
    } else if (mode == 5) {
        Request req;
        s32 kind = PlayerBody_isInAir(owner) ? 1 : 29;
        f32 scale = PlayerBody_getMotionLength(owner);
        req.kind = kind;
        req.scale = scale * 0.8f;
        req.value = 6;
        s32 result = playerState_createFromInput(owner, &req);
        if (result)
            return result;
    } else if (mode == 6) {
        return (s32)PlayerDummy_create();
    }
    CatchAction_drawBlur(self, 0);
    return 0;
}
