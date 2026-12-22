#include "common.h"

/* Layouts and names are inferred from the calls and the field accesses. */
struct Action;
/* A pointer to member as the compiler stores it. */
struct Step {
    s32 (*function)(Action *);
    s32 delta;
};
struct State {
    u8 pad0[0x2C];
    Step step;
    u8 pad34[0xC];
    f32 unk40;
    u8 pad44[0x14];
    f32 unk58;
    u8 pad5C[0xC];
    f32 unk68;
};
struct Action {
    u8 pad0[0xC];
    State *state;
};
struct Range {
    f32 unk0[7];
};
struct Limits {
    f32 unk0, unk4, unk8, unkC, unk10, unk14;
    s32 flags;
    f32 unk1C, unk20;
};
struct Camera {
    u8 pad0[0x180];
    Range yaw, pitch;
    u8 pad1B8[0x1D4 - 0x1B8];
    f32 unk1D4, unk1D8;
    u8 pad1DC[4];
    f32 unk1E0, unk1E4, unk1E8;
    u8 pad1EC[0x204 - 0x1EC];
    Limits limits;
    f32 unk228, unk22C;
};

extern "C" {
extern const Step D_0070FD48; /* the step func_005A4780 */
s32 func_005A4780(Action *);
f32 func_003320BC(Range *, f32, f32, f32);
}

/* Sets the camera limits for the current step of the action. */
extern "C" void func_005A72E8(Action *self, Camera *camera)
{
    Range *yaw = &camera->yaw;
    Limits *limits = &camera->limits;
    State *state = self->state;
    /* matching device: keep the action live past the two addresses, so that they come first. */
    asm("" : "+r"(self));
    /* matching device: the comparison of two member pointers, written out so that the offset comes from the shared
       constant. */
    if (state->step.function == func_005A4780
        && (state->step.delta == D_0070FD48.delta || state->step.function == 0)) {
        f32 zero = 0.0f;
        camera->limits.unk1C = state->unk40;
        camera->limits.unk20 = zero;
        camera->limits.flags &= ~0x40;
        camera->limits.unk4 = 0.1f;
        camera->limits.unk10 = 0.1f;
        camera->limits.unk0 = 11.0f;
        camera->limits.unk8 = zero;
        camera->limits.unk14 = zero;
        camera->limits.unkC = 4.0f;
        camera->unk228 = state->unk58;
        camera->unk22C = zero;
        camera->unk1E4 = camera->unk1E8 = camera->unk1E0 = state->unk40;
        camera->unk1D8 = zero;
        camera->unk1D4 = zero;
    } else {
        f32 zero = 0.0f;
        limits->unk1C = state->unk68;
        limits->unk20 = zero;
        limits->unk4 = zero;
        limits->unk0 = 16.0f;
        limits->unk10 = zero;
        limits->unk8 = 0.1f;
        limits->unk14 = 0.1f;
        limits->unkC = 10.0f;
        limits->flags &= ~0xCA;
        func_003320BC(&camera->yaw, 0.12217303f, -3.1415927f, 3.1415927f);
        func_003320BC(&camera->pitch, -0.061086517f, -3.1415927f, 3.1415927f);
    }
}
