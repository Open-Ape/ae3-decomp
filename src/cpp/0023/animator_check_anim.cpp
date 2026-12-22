/* Counts the nodes of an animator that a motion does not drive. Layouts and most names are inferred from the
   accesses. */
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

struct Animator {
    u8 pad00[0xC4];
    s32 nodeCount;

    int checkAnim(int motionId, int allowed, bool report);
};

extern "C" {
extern const char D_006EA010[], D_006EA190[];
/* matching device: declared as returning the handle, so that its result slot is the hidden first argument. */
MotionHandle func_0025F5DC(u32) throw();
s32 func_0023C168(Animator *, const Name *) throw();
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
void func_0036EDE8(void *) throw();
}

int Animator::checkAnim(int motionId, int allowed, bool report)
{
    MotionHandle handle = func_0025F5DC(motionId);
    s32 count = nodeCount;
    s16 *driven = (s16 *)func_0036EDAC(count * sizeof(s16), D_006EA010, D_006EA190);
    for (s32 i = 0; i < count; i++)
        driven[i] = 0;

    s32 found = 0;
    s32 tracks = handle.motion->trackCount();
    for (s32 i = 0; i < tracks; i++) {
        Name name = *handle.motion->trackName(i);
        s32 node = func_0023C168(this, &name);
        if (node >= 0) {
            driven[node] = 1;
            found++;
        }
    }

    s32 missing = count - found;
    if (allowed < missing) {
        for (s32 i = 0; i < count; i++) {
        }
    }
    func_0036EDE8(driven);
    return missing;
}
