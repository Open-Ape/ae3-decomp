// Applies one frame of a face animation to a character: the eye and mouth textures are picked by texture number.
/* matching device: -fno-exceptions leaves out the cleanup code for the motion handles. */
#include "common.h"

struct Name { u128 a, b; };
struct Puppet;

/* Field names are inferred from their uses. */
struct FaceKey {
    f32 texture;
    u8 pad[0x2C];
};

struct FaceMotion {
    virtual ~FaceMotion();
    virtual void slot2();
    virtual s32 trackCount();
    virtual s32 findTrack(const Name &);
    virtual void slot5();
    virtual void slot6();
    virtual void sample(FaceKey *, s32, f32);
};

struct MotionHandle {
    FaceMotion *motion;
    MotionHandle(const MotionHandle &);
    ~MotionHandle() { delete motion; }
    FaceMotion *operator->() const { return motion; }
};

struct FacePart {
    const char *material, *texture, *format;
};
struct FaceParts {
    FacePart eye, mouth;
};

extern "C" {
extern const FaceParts D_00699CE0[];
MotionHandle I3dMotionHandle_construct(s32);
Name Octaword_fromText(const char *) throw();
void *MemoryManager_allocate(s32, const char *, const char *);
void MemoryManager_free(void *);
void Puppet_replaceMaterialTexture(Puppet *, const Name &, const Name &, const Name &);
s32 sprintf(char *, const char *, ...);
}

class NpcFaceAnimManager {
public:
    enum NpcType { FIRST };
    static void set(NpcType, Puppet *, s32, f32, s32);
};

static inline s32 findTrack(const MotionHandle &motion, const Name &name)
{
    return motion->findTrack(name);
}

void NpcFaceAnimManager::set(NpcType type, Puppet *puppet, s32 animation, f32 time, s32 parts)
{
    char text[64];
    MotionHandle motion = I3dMotionHandle_construct(animation);
    FaceKey *keys = (FaceKey *)MemoryManager_allocate(motion->trackCount() * sizeof(FaceKey), "FACEANIM", "static void NpcFaceAnimManager::set(NpcFaceAnimManager::NpcType, Puppet*, int, float, int)");
    motion->sample(keys, 0, time);
    bool eye = parts & 1;
    if (eye) {
        s32 track = findTrack(motion, Octaword_fromText("eyeCtrl"));
        if (track >= 0) {
            sprintf(text, D_00699CE0[type].eye.format, (s32)(keys[track].texture + 0.5f));
            Name material = Octaword_fromText(D_00699CE0[type].eye.material);
            Name texture = Octaword_fromText(D_00699CE0[type].eye.texture);
            Puppet_replaceMaterialTexture(puppet, material, Octaword_fromText(text), texture);
        }
    }
    if (parts & 2) {
        s32 track = findTrack(motion, Octaword_fromText("mouthCtrl"));
        if (track >= 0) {
            sprintf(text, D_00699CE0[type].mouth.format, (s32)(keys[track].texture + 0.5f));
            Name material = Octaword_fromText(D_00699CE0[type].mouth.material);
            Name texture = Octaword_fromText(D_00699CE0[type].mouth.texture);
            Puppet_replaceMaterialTexture(puppet, material, Octaword_fromText(text), texture);
        }
    }
    MemoryManager_free(keys);
}
