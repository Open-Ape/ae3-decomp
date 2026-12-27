/* matching device: built without moves of instructions and without filled delay slots. */
#include "game/scripts/mot_stream.h"

/* A light of the scene, as far as it is needed here. */
struct SceneLight {
    u8 unknown_00[0x40];
    bool isOff;
};

extern "C" {

void *getSceneManager();                                          /* all scenes */
Scene *SceneManager_getFirst(void *scenes);                             /* the present one */
SceneLight *Scene_findLight(Scene *scene, const simd::Octaword *name);    /* finds a light */
void Float4Keys_destroy(Float4Key *first, Float4Key *last, s32 unused);
void Float4Track_destruct_base(Float4Track *track);
void IntTrack_destruct(IntTrack *track);
void ColorTrack_destruct(ColorTrack *track);
void DemoNode_destruct(PoseTrack *node);

/* Switches the light off; the scene keeps it. */
void LightTrack_destruct(LightTrack *self)
{
    Float4Track *parameters = &self->parameters;
    SceneLight *light = Scene_findLight(SceneManager_getFirst(getSceneManager()), &self->name);
    s32 zero = 0;
    asm("" : "+r"(zero));
    if (light)
        light->isOff = true;
    Float4Keys_destroy(self->parameters.first, self->parameters.last, zero);
    Float4Track_destruct_base(parameters);
    IntTrack_destruct(&self->states);
    ColorTrack_destruct(&self->colors);
    DemoNode_destruct(&self->place);
    asm volatile("");       /* matching device: the call does not become a jump */
}

}
