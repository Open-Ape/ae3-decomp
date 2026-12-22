/* Returns the current posture of an animator, sampling its motions first when it is out of date. A single motion is
   sampled into the scratchpad when it fits there and to the heap otherwise; several go through the blender. Layouts
   and most names are inferred from the accesses.
   matching device: -fforce-addr loads the constant 1.0f through an address register. */
#include "common.h"

struct I3mPosture_s {
    u128 scale, rotation, position;
};

/* Only the slots that are called here are known. */
struct Motion {
    virtual ~Motion() throw();
    virtual void slot2();
    virtual s32 trackCount() throw();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void sample(f32 time, I3mPosture_s *out, s32 mode) throw();
};

/* Owns the motion it holds. */
struct MotionHandle {
    Motion *motion;
    MotionHandle(const MotionHandle &);
    ~MotionHandle() { delete motion; }
};

struct Layer {
    s32 clip;
    f32 time;
    f32 weight;
    s32 parts;
    s32 trackCount;
    void *targets;
};

struct AnimBlender {
    void *owner;
    s32 layerCount;
    Layer layers[4];

    void getMotion(I3mPosture_s *out, int mode);
    void setTimeAndWeight(s32 index, f32 time, f32 weight)
    {
        layers[index].time = time;
        layers[index].weight = weight;
    }
    void setParts(s32 index, s32 parts) { layers[index].parts = parts; }
};

struct Animator {
    s32 ready;
    s32 field04, field08;
    s32 motionCount;
    s32 motionIds[4];
    /* Taken off a weight of 1; the first is not used. */
    f32 fades[4];
    f32 times[4];
    s32 parts[4];
    u8 pad50[9];
    bool initialized;
    s32 postureCapacity;
    I3mPosture_s *postures;
    u8 pad64[0x124 - 0x64];
    /* The first value holds the number of tracks, the bone of each track follows. */
    u16 *boneOfTrack;
    u8 pad128[0x134 - 0x128];
    AnimBlender *blender;

    I3mPosture_s *getPosture();
};

extern "C" {
extern const char D_006EA010[], D_006EA160[];
void func_0023B680(Animator *) throw();
/* matching device: declared as returning the handle, so that its result slot is the hidden first argument. */
MotionHandle func_0025F5DC(u32) throw();
/* Take and give back one 4 KB page of the scratchpad. */
void *func_0015AAA4(s32 page) throw();
void func_0015AAC8(s32 page) throw();
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
void func_0036EDE8(void *) throw();
}

static inline I3mPosture_s *takePostures(bool small, s32 count, const char *function)
{
    I3mPosture_s *postures;
    if (small) {
        postures = (I3mPosture_s *)func_0015AAA4(0);
        func_0015AAA4(1);
        func_0015AAA4(2);
        func_0015AAA4(3);
    } else {
        postures = (I3mPosture_s *)func_0036EDAC(count * sizeof(I3mPosture_s), D_006EA010, function);
    }
    return postures;
}

static inline void givePostures(bool small, I3mPosture_s *postures)
{
    if (small) {
        func_0015AAC8(0);
        func_0015AAC8(1);
        func_0015AAC8(2);
        func_0015AAC8(3);
    } else {
        func_0036EDE8(postures);
    }
}

I3mPosture_s *Animator::getPosture()
{
    if (!initialized)
        func_0023B680(this);
    if (ready == 1)
        return postures;
    if (motionCount == 1) {
        MotionHandle handle = func_0025F5DC(motionIds[0]);
        s32 count = handle.motion->trackCount();
        bool small = count <= 256;
        I3mPosture_s *sampled = takePostures(small, count, D_006EA160);
        handle.motion->sample(times[0], sampled, 0x111);
        for (s32 i = 0; i < boneOfTrack[0]; i++) {
            u16 bone = boneOfTrack[i + 1];
            if (bone != 0xFFFF)
                postures[bone] = sampled[i];
        }
        givePostures(small, sampled);
    } else {
        blender->setTimeAndWeight(0, times[0], 1.0f);
        blender->setParts(0, 7);
        for (s32 i = 1; i < motionCount; i++) {
            blender->setTimeAndWeight(i, times[i], 1.0f - fades[i]);
            blender->setParts(i, parts[i]);
        }
        blender->getMotion(postures, 0x111);
    }
    ready = 1;
    return postures;
}
