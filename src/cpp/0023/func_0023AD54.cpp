/* Samples a clip into a scratch pose and blends the chosen channels of each target joint into the output pose.
   Names are inferred. */
#include "common.h"

struct Transform {
    u128 scale, rotation, position;
};

struct Clip;
struct ClipTable {
    void *slot0;
    void (*release)(Clip *);
    void *slot2;
    s32 (*count)(Clip *);
    void *slot4[3];
    void (*sample)(Clip *, Transform *, s32, f32);
};
struct Clip {
    ClipTable *vt;
};

struct Target {
    s16 index;
    s16 blend;
};

struct Layer {
    s32 clip;
    s32 pad4, pad8;
    s32 parts; /* 1 rotation, 2 scale, 4 position */
    s32 pad10;
    Target *targets;
};

extern "C" {
void func_0025F5DC(Clip **, s32);
void func_003AC370(u128 *, const u128 *, const u128 *, f32);
void func_003BD3F8(u128 *, const u128 *, const u128 *, f32);

void func_0023AD54(Layer *self, Transform *out, Transform *pose, s32 mode, f32 time, f32 weight)
{
    Clip *clip;
    func_0025F5DC(&clip, self->clip);
    s32 n = clip->vt->count(clip);
    clip->vt->sample(clip, pose, mode, time);
    for (s32 i = 0; i < n; i++) {
        s32 index = self->targets[i].index;
        if (index >= 0) {
            if (self->targets[i].blend == 0) {
                out[index] = pose[i];
            } else {
                Transform *to = &out[index];
                Transform *from = &pose[i];
                if (self->parts & 1)
                    func_003AC370(&to->rotation, &to->rotation, &from->rotation, weight);
                if (self->parts & 2)
                    func_003BD3F8(&to->scale, &to->scale, &from->scale, weight);
                if (self->parts & 4)
                    func_003BD3F8(&to->position, &to->position, &from->position, weight);
            }
        }
    }
    if (clip)
        clip->vt->release(clip);
}
}
