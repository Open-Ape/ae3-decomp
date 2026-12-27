#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 Octaword_fromText();
s32 EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(f32 *, f32);
f32 Timer_get();
void Timer_advance(void *, f32);
s32 PathMotion_takeDragRequest();
extern s32 DraggingState_vtable;
extern s32 D_0071A260;

/* Waits at least one second, then starts to move the object when somebody drags it. */
void DragPath_IdleState_onUpdate(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    if (Timer_get(temp_s0) > 1.0f) {
        if (PathMotion_takeDragRequest(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14)) != 0) {
            temp_s0_2 = _Znwj(0x60);
            Octaword_fromText(sp, &D_0071A260);
            EntityState_construct_base(temp_s0_2, sp);
            *temp_s0_2 = &DraggingState_vtable;
            Timer_set((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
            EntityState_changeTo(arg0, temp_s0_2);
        }
    }
}
