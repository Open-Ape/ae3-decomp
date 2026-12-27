/* matching device: -fno-schedule-insns, -fno-delayed-branch and a pending list limit of six
 * keep the stores grouped and the counter address in the branch delay slot. */
#include "common.h"
#include "m2c_macros.h"

void CatchTarget_strike(void *, s32);
void CatchAction_prepareSuccess(void *);
typedef float Vec __attribute__((vector_size(16)));
f32 simd_getY(Vec);
u128 Vector_withHeight(u128, f32);
extern f32 game_pictureRate;

/* Stops the player, signals the strike and sets the release delay to 0.4 seconds on land or 0.05 seconds while swimming. */
void SimpleCatch_beginApproach(void *arg0)
{
    void *actor = M2C_FIELD(arg0, void **, 0x20);
    void *self = arg0;
    /* matching device: use the saved receiver for the flag after loading the actor. */
    __asm__("" : "+r"(self) : "r"(actor));
    s32 flags = M2C_FIELD(actor, s32 *, 0x48C);
    M2C_FIELD(actor, u8 *, 0x851) = M2C_FIELD(self, u8 *, 0x198);
    M2C_FIELD(actor, s32 *, 0x48C) = flags | 0x100;

    s128 v = Vector_withHeight(0, 0.0f);
    M2C_FIELD(actor, s128 *, 0x220) = v;
    M2C_FIELD(actor, s128 *, 0x210) = v;
    M2C_FIELD(actor, s128 *, 0x230) = v;
    M2C_FIELD(actor, f32 *, 0x204) = 0.0f;
    M2C_FIELD(actor, f32 *, 0x200) = 0.0f;
    /* matching device: materialize the packed zero in a GPR before the call. */
    s128 zero = 0;
    __asm__("" : "+r"(zero));
    f32 value = simd_getY((Vec)zero);
    void *table = M2C_FIELD(actor, void **, 0x40C);
    M2C_FIELD(actor, f32 *, 0x250) = value;
    M2C_FIELD(actor, f32 *, 0x24C) = value;
    M2C_FIELD(actor, f32 *, 0x254) = value;
    M2C_FIELD(actor, f32 *, 0x240) = 0.0f;
    M2C_FIELD(actor, f32 *, 0x244) = 0.0f;
    CatchTarget_strike(M2C_FIELD(table, void ***, 4)[M2C_FIELD(table, s32 *, 0x1C)],
                  M2C_FIELD(self, s32 *, 0x180) != 0);
    CatchAction_prepareSuccess(self);
    u8 test = M2C_FIELD(self, u8 *, 0x198);
    s32 *counter = (s32 *)(self + 0x194);
    /* matching device: form the counter address once for both paths. */
    __asm__("" : "+r"(counter));
    if (test)
        *counter = game_pictureRate * 0.05f;
    else
        *counter = game_pictureRate * 0.4f;
}
