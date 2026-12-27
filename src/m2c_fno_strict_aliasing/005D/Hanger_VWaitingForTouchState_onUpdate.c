/* matching device: disable strict aliasing for the two stack Name copies. */
#include "common.h"

typedef struct { u128 a, b; } Name;
extern Name D_00718850;
extern const char D_00718870[], D_00718880[], D_00718898[], D_007188A0[];
extern void *Hanger_VWaitingForEscape_vtable[];
void *_Znwj(u32);
void cameras_shake(f32, f32, f32, f32);
void vibration_play(s32, Name *, f32, f32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
u8 luaParam_getFlag(const char *);
void luaParam_setNamespaceFromEntity(void *);
void MessagePipe_sendText(void *, const char *);
s32 MessagePipe_takeText(void *, const char *);

/* Waits until the player grabs the bar; then the controller shakes, the camera too if the settings want it, and the
 * bar begins to slide. */
void Hanger_VWaitingForTouchState_onUpdate(u8 *self)
{
    Name name;

    Timer_advance(self + 0x40, 1.0f);
    if (MessagePipe_takeText(*(u8 **)(self + 0x14) + 0x1D0, D_00718870)) {
        u8 *owner = *(u8 **)(self + 0x14);
        u8 *object;
        name = D_00718850;
        vibration_play(0, &name, 1.0f, 0.3f);
        luaParam_setNamespaceFromEntity(owner);
        if (luaParam_getFlag(D_00718880) == 1)
            cameras_shake(2.1f, 2.2f, 5.0f, 20.0f);
        MessagePipe_sendText(*(u8 **)(self + 0x14) + 0x1D0, D_00718898);
        object = _Znwj(0x50);
        name = Octaword_fromText(D_007188A0);
        EntityState_construct_base(object, &name);
        *(void ***)object = Hanger_VWaitingForEscape_vtable;
        Timer_set(object + 0x40, 0.0f);
        object[0x44] = 0;
        EntityState_changeTo(self, object);
    }
}
