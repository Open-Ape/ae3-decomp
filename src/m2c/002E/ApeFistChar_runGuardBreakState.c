#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct {
    u8 pad[0x98];
    f32 duration;
    u8 tail[0xC0 - 0x9C];
} Entry;
typedef struct {
    u8 pad[0x238];
    s32 handle;
    s32 pad23C;
    f32 value;
    s32 pad244;
    f32 factor;
    s32 pad24C[2];
    f32 timer;
    u8 pad258[0x2A4 - 0x258];
    s32 index;
    u8 pad2A8[0x2D30 - 0x2A8];
    u8 active;
} Obj;

extern f32 game_pictureTime;
extern Entry D_006943B0[];
extern char D_00701C50[];
int effects_playFocusLines(void);
void ApeFistChar_startMotionLooped(Obj *, Entry *);
s32 Task_getStep(void *);
void Task_nextStep(void *);
void ApeFistChar_setLampColor(Obj *, s32);
void ApeFistChar_changeState(Obj *, s32, void *);
void ApeFistChar_move(Obj *);
void ApeFistChar_updateModel(Obj *);
void Octaword_fromText(Name *, const char *);
void vibration_play(s32, Name *, f32, f32);

static inline f32 maximum(f32 a, f32 b)
{
    f32 result;
    /* matching device: use the EE floating-point maximum instruction. */
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* State 5: the guard has been broken, so the fighter cannot act for one second and has a red lamp; without health it
 * falls down instead. */
void ApeFistChar_runGuardBreakState(Obj *self, void *arg1)
{
    switch (Task_getStep(arg1)) {
    case 0:
        self->index = 0;
        if (self->value <= 0.0f) {
            ApeFistChar_changeState(self, 8, arg1);
            ApeFistChar_updateModel(self);
            effects_playFocusLines();
            return;
        }
        self->factor = maximum(1.0f, 0.0f);
        ApeFistChar_setLampColor(self, 2);
        ApeFistChar_startMotionLooped(self, &D_006943B0[self->index]);
        self->timer = 0.0f;
        /* matching device: keep self live between the timer store and the active flag test. */
        __asm__ volatile("" : : "r"(self));
        if (self->active) {
            Name n;
            Octaword_fromText(&n, D_00701C50);
            vibration_play(self->handle, &n, 1.0f, 1.0f);
        }
        Task_nextStep(arg1);
        break;
    case 1:
        self->timer += game_pictureTime;
        if (D_006943B0[self->index].duration < self->timer) {
            ApeFistChar_changeState(self, -1, arg1);
            ApeFistChar_setLampColor(self, 0);
        }
        break;
    }
    ApeFistChar_move(self);
    ApeFistChar_updateModel(self);
}
