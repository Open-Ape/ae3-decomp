/* matching device: -Os -G0 -fno-delayed-branch preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

typedef struct { s32 a, b; } Pair;

void PlayerFace_setMood();
void PlayerBody_land();
void PlayerBody_hideGadget();
void PlayerBody_closeGadgetSelect();
void *PlayerBody_getMotionPlayer(void *);
s32 PlayerState_updateAll();
void PlayerGrip_grab();
extern Entity *currentPlayer;
extern s128 D_00710DD0; /* "iHanger" */
extern const Pair D_00710E38;
extern const Pair PlayerHangerState_Step_BeginHang;

/* First step of hanging: grabs the hanger and hides the gadget, then goes on normally or with a hit. */
s32 PlayerHangerState_begin(void *arg0) {
    HangerPart *hanger;
    s32 var_t6;
    s32 var_t7;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x5836;
    PlayerBody_closeGadgetSelect(temp_s0);
    PlayerFace_setMood(temp_s0 + 0x2E8, 0);
    hanger = currentPlayer->vtable->query(currentPlayer, D_00710DD0);
    M2C_FIELD(arg0, s32 *, 0x34) = hanger;
    PlayerGrip_grab(hanger);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    PlayerBody_hideGadget(temp_s0);
    PlayerBody_land(temp_s0);
    PlayerBody_getMotionPlayer(temp_s0);
    if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
        var_t7 = D_00710E38.a;
        var_t6 = D_00710E38.b;
    } else {
        /* matching device: preserve address of the selected pair. */
        register const Pair *pair asm("t4") = &PlayerHangerState_Step_BeginHang;
        /* matching device: constrain the lifetime of pair. */
        __asm__("" : "+r"(pair));
        var_t7 = PlayerHangerState_Step_BeginHang.a;
        /* matching device: preserve the neighboring load and store order. */
        __asm__("" : "+r"(var_t7));
        var_t6 = pair->b;
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = var_t7;
    M2C_FIELD(arg0, s32 *, 0x30) = var_t6;
    return PlayerState_updateAll(arg0);
}
