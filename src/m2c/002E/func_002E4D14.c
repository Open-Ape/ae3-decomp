#include "common.h"

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
typedef struct {
    u8 pad[0x680];
    s128 worldInput, input, rightWorldInput, rightInput;
    u8 pad6C0[0x14];
    f32 speed, rightSpeed;
    s32 pressedButtons, heldButtons;
    s32 newlyPushed, pushed; /* sticks that are pushed all the way. 1: left, 2: right */
    s32 pad6EC;
    s16 frames;
    s16 pad6F2;
    s32 flags;
} State;

/* A stick as in src/vu0_fno_sched_interblock/0026/stick_direction.cpp, together with what stands before it. */
typedef struct {
    u8 pad[0x20];
    s128 direction;
    u8 pad30[0x10];
    s128 world;
    u8 pad50[0x10];
    f32 length;
    u8 pad64[0xC];
} Stick;
extern Stick D_00649730[];
extern s32 D_006496F8[]; /* the buttons that are held and that have just been pressed */

/* Takes over the input of this frame, or clears it while the owner cannot be moved. */
void func_002E4D14(State *s)
{
    Stick *in = D_00649730;
    s32 *buttons = D_006496F8;
    s32 bits = 0;

    if ((s->flags & 0x2000000) || s->frames > 0) {
        s->speed = 0;
        s->worldInput = 0;
        s->rightSpeed = 0;
        s->input = 0;
        s->pressedButtons = 0;
        s->rightWorldInput = 0;
        s->heldButtons = 0;
        s->rightInput = 0;
        s->newlyPushed = 0;
        s->pushed = 0;
        return;
    }

    s->worldInput = in[0].world;
    s->pressedButtons = buttons[1];
    s->input = in[0].direction;
    /* matching device: keep the length of the first stick in f0 through both comparisons. */
    register f32 speed asm("$f0") = in[0].length;
    s->speed = speed;
    s->rightWorldInput = in[1].world;
    s->rightInput = in[1].direction;
    s->rightSpeed = in[1].length;
    s->heldButtons = buttons[0];

    if (speed >= 1.0f)
        bits = 1;
    if (s->rightSpeed >= 1.0f)
        bits |= 2;
    s->newlyPushed = (bits ^ s->pushed) & bits;
    s->pushed = bits;
    if (s->speed > 1.0f)
        s->speed = 1.0f;
    if (s->rightSpeed > 1.0f)
        s->rightSpeed = 1.0f;
}
