/* Starts a motion on an animator: looks the motion up by its id, maps each of its tracks to a bone of the model and back,
 * and binds the other detail levels. Layouts and most names are inferred from the accesses. */
#include "common.h"

struct Name {
    u128 lo, hi;
};

/* Only the slots that are called here are known. */
struct Motion {
    virtual ~Motion() throw();
    virtual void slot2();
    virtual s32 trackCount() throw();
    virtual void slot4();
    virtual const Name *trackName(s32 track) throw();
};

/* Owns the motion it holds. */
struct MotionHandle {
    Motion *motion;
    MotionHandle(const MotionHandle &);
    ~MotionHandle() { delete motion; }
};

/* The first value holds the number of entries, the entries follow. */
struct IndexMap {
    s32 capacity;
    s16 *values;
};

struct Model {
    u8 pad00[0x40];
    s32 levelCount;
    u8 pad44[0xC8];
    s32 *field10C;
};

struct Animator {
    s32 field00, field04, field08, field0C;
    s32 motionId;
    u8 pad14[0x45];
    bool ready;
    u8 pad5A[0x6A];
    s32 boneCount;
    u8 padC8[0x58];
    IndexMap boneOfTrack, trackOfBone;
    u8 pad130[8];
    Model *model;
    void reservePostureArray(s32) throw();
};

extern "C" {
void func_0023B680(Animator *) throw();
void func_0023C87C(Animator *, s32, f32) throw();
void func_0023C860(Animator *, s32, f32) throw();
/* matching device: declared as returning the handle, so that its result slot is the hidden first argument. */
MotionHandle func_0025F5DC(u32) throw();
void func_0023BDCC(Animator *, s32) throw();
void func_0023BEA8(Animator *, s32) throw();
s32 func_0023C168(Animator *, const Name *) throw();
void func_00269820(s32 *) throw();
void func_0023BA7C(Animator *, s32) throw();
}

/* Stores the bone of a track, or -1 when the model has none. */
static inline void setBone(IndexMap &map, s32 track, s32 bone)
{
    s32 offset = track * sizeof(s16);
    s16 *slot = (s16 *)(offset + (s32)map.values) + 1;
    /* matching device: form the whole slot address before the test. */
    asm("" : "+r"(slot));
    s32 value = bone;
    if (bone < 0) {
        value = -1;
        /* matching device: keep the branch instead of a conditional move. */
        asm("" : "+r"(value));
    }
    *slot = value;
}

extern "C" void func_0023C1D8(Animator *self, s32 id)
{
    if (!self->ready)
        func_0023B680(self);
    func_0023C87C(self, 0, 0.0f);
    func_0023C860(self, 0, 1.0f);
    self->motionId = id;
    self->field0C = 1;

    MotionHandle handle = func_0025F5DC(id);
    s32 trackCount = handle.motion->trackCount();
    self->reservePostureArray(trackCount);
    func_0023BDCC(self, trackCount + 1);
    self->boneOfTrack.values[0] = trackCount;
    func_0023BEA8(self, self->boneCount + 1);
    s16 *tracks = self->trackOfBone.values;
    s32 boneCount = self->boneCount;
    tracks[0] = boneCount;
    for (s32 i = 0; i < boneCount; ++i)
        tracks[i + 1] = -1;

    for (s32 i = 0; i < trackCount; ++i) {
        Name name = *handle.motion->trackName(i);
        s32 bone = func_0023C168(self, &name);
        setBone(self->boneOfTrack, i, bone);
        /* The game stores the bone here, not the track. */
        if (bone >= 0)
            self->trackOfBone.values[bone + 1] = bone;
    }

    if (self->model->field10C)
        func_00269820(self->model->field10C);
    for (s32 level = 1; level < self->model->levelCount; ++level)
        func_0023BA7C(self, level);
    self->field00 = 0;
    self->field04 = 0;
    self->field08 = 0;
}
