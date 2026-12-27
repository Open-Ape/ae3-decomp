#include "common.h"

typedef struct {
    u8 pad[0x70];
    s32 i70;
    f32 f74;
    u8 pad1[0x80 - 0x78];
    u128 q80;
    u128 q90;
    u128 qA0;
    f32 fB0;
    f32 fB4;
    u8 pad2[0xBC - 0xB8];
    f32 fBC;
    f32 fC0;
    f32 fC4;
    u8 pad3[0x478 - 0xC8];
    u8 b478;
    u8 pad4[0x770 - 0x479];
    u128 q770;
} Body;

struct PlayerHanging {
    virtual void key();
    /* matching device: throw() keeps the delete call in the deleting copy. */
    virtual ~PlayerHanging() throw();
    u8 pad[0x20 - 4];
    Body *body;
    u8 pad2[0x38 - 0x24];
    bool b38;
};

extern u8 PlayerState_vtable[];
extern "C" void PlayerBody_showGadget(Body *) throw();
extern "C" void PlayerState_deleteInner(PlayerHanging *) throw();

PlayerHanging::~PlayerHanging() throw()
{
    Body *b;

    b = body;
    b->f74 = 0;
    b->i70 = 0;
    b->q80 = 0;
    b->qA0 = 0;
    b->q90 = 0;
    b->q770 = 0;
    b->fBC = b->f74;
    b->fC4 = b->f74;
    b->fC0 = b->f74;
    b->fB4 = b->f74;
    b->fB0 = b->f74;
    if (b38) {
        b->b478 = 1;
    }
    PlayerBody_showGadget(b);
    *(void **)this = PlayerState_vtable;
    PlayerState_deleteInner(this);
}
