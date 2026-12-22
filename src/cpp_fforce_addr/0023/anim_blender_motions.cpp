/* Samples the layers of an animation blender into one posture. The samples go to the scratchpad when they fit there
   and to the heap otherwise. Layouts and most names are inferred from the accesses.
   matching device: -fforce-addr keeps the address of each layer apart from its byte offset. */
#include "common.h"

struct I3mPosture_s {
    u128 scale, rotation, position;
};

/* Only the slots that are called here are known. */
struct Motion {
    virtual ~Motion() throw();
    virtual void slot2();
    virtual s32 trackCount() throw();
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

    void getMotion(I3mPosture_s *out, float time0, float time1, float weight, int mode);
    void getMotion(I3mPosture_s *out, int mode);
    void sampleLayer(s32 index, I3mPosture_s *out, I3mPosture_s *scratch, s32 mode);
};

extern "C" {
extern const char D_006EA010[], D_006EA018[], D_006E9FC8[];
/* matching device: declared as returning the handle, so that its result slot is the hidden first argument. */
MotionHandle func_0025F5DC(u32) throw();
/* Take and give back one 4 KB page of the scratchpad. */
void *func_0015AAA4(s32 page) throw();
void func_0015AAC8(s32 page) throw();
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
void func_0036EDE8(void *) throw();
void func_0023AD54(Layer *, I3mPosture_s *out, I3mPosture_s *scratch, s32 mode, f32 time, f32 weight) throw();
}

inline void AnimBlender::sampleLayer(s32 index, I3mPosture_s *out, I3mPosture_s *scratch, s32 mode)
{
    func_0023AD54(&layers[index], out, scratch, mode, layers[index].time, layers[index].weight);
}

static inline s32 max(s32 a, s32 b)
{
    s128 t;
    /* matching device: the packed maximum and the move of its low word. */
    asm("pmaxw %0,%1,%2" : "=r"(t) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(a) : "r"(t));
    return a;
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

void AnimBlender::getMotion(I3mPosture_s *out, float time0, float time1, float weight, int mode)
{
    MotionHandle first = func_0025F5DC(layers[0].clip);
    MotionHandle second = func_0025F5DC(layers[1].clip);
    s32 count = max(first.motion->trackCount(), second.motion->trackCount());
    bool small = count <= 256;
    I3mPosture_s *postures = takePostures(small, count, D_006E9FC8);
    func_0023AD54(&layers[0], out, postures, mode, time0, weight);
    func_0023AD54(&layers[1], out, postures, mode, time1, weight);
    givePostures(small, postures);
}

void AnimBlender::getMotion(I3mPosture_s *out, int mode)
{
    s32 count = 0;
    for (s32 i = 0; i < layerCount; i++) {
        Layer *layer = &layers[i];
        if (count < layer->trackCount)
            count = layer->trackCount;
    }
    bool small = count <= 256;
    I3mPosture_s *postures = takePostures(small, count, D_006EA018);
    for (s32 i = 0; i < layerCount; i++)
        sampleLayer(i, out, postures, mode);
    givePostures(small, postures);
}
