#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
int getPlayer(void);
void CatchAction_construct_base(void *, void *);
int AimList_add(void *, void *);
void AimList_clear(void *);
u128 Vector_withHeight(u128, f32);
void SearchCone_construct(void *, s32, s128, s128, f32, f32, f32);
void CatchTarget_construct_base(s32 **, s32, s32, s32, s32, f32);
extern s32 PlayerCaught_vtable;
extern s32 CatchTarget_Player_vtable;

/* Creates the action for a captured player and replaces the catch list with the player as its only target. */
s32 **PlayerCaught_create(void *arg)
{
    s128 params[3];
    s32 **item;
    s32 **state;
    u8 *list;

    u8 *owner = arg;
    state = _Znwj(0x1A0);
    CatchAction_construct_base(state, owner);
    list = M2C_FIELD(owner, void **, 0x40C);
    *state = &PlayerCaught_vtable;
    AimList_clear(list);
    f32 height = M2C_FIELD(owner, f32 *, 0x5C);
    M2C_FIELD(list, s32 *, 0x18) = 0x14;
    s128 vector = M2C_FIELD(owner, s128 *, 0x20);
    M2C_FIELD(list, s32 *, 0x1C) = 0;
    u128 pos = Vector_withHeight(vector, height);

    f32 distance = 10.0f;
    /* matching device: pin the angle to the middle argument register. */
    register f32 angle asm("$f13") = 3.1415923f;
    f32 radius = 20.0f;
    SearchCone_construct(params, 8, (s128)pos, (s128)0, distance, angle, radius);

    item = _Znwj(0x80);
    CatchTarget_construct_base(item, getPlayer(), (s32)params, (s32)owner, 18, 1.0f);
    *item = &CatchTarget_Player_vtable;
    AimList_add(list, item);
    return state;
}
