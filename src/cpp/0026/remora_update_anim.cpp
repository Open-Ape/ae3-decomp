// Builds the table that maps each skeleton joint to its 1-based index in the attached model asset.
#include "common.h"

struct Name {
    u128 a, b;
    const char *text() const { return (const char *)this; }
};
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Asset;
struct Attachment;

extern "C" {
extern char D_006ECE98[], D_006ECE70[];
s32 func_00253680(Asset *);
const char *func_00253698(Asset *, s32);
s32 func_0023C1A8(Skeleton *);
Name func_0023C1B0(Skeleton *, s32);
void *func_0036EDAC(s32, const char *, const char *);
void func_0036EDE8(void *);
void func_00269820(Attachment *);
s32 strcmp(const char *, const char *);
}

struct JointMap {
    s16 count;
    s16 index[1];
};

/* Field names are inferred from their uses. */
class RemoraObjectImpl {
    Name name;
    Model *owner;
    Asset *asset;
    Attachment *attachment;
    void *world, *local;
    bool ready, active;
    s32 capacity;
    JointMap *map;

public:
    void updateAnim();
};

void RemoraObjectImpl::updateAnim()
{
    if (ready)
        return;

    Skeleton *skeleton = owner->skeleton;
    s32 count = func_00253680(asset);
    s32 joints = func_0023C1A8(skeleton);
    s32 needed = joints + 1;
    if (capacity < needed) {
        func_0036EDE8(map);
        map = (JointMap *)func_0036EDAC(joints * 2 + 1, D_006ECE98, D_006ECE70);
        capacity = needed;
    }
    map->count = joints;
    for (s32 i = 0; i < joints; i++) {
        Name joint = func_0023C1B0(skeleton, i);
        const char *text = joint.text();
        map->index[i] = -1;
        for (s32 j = 0; j < count; j++) {
            if (strcmp(func_00253698(asset, j), text) == 0) {
                map->index[i] = j;
                break;
            }
        }
    }
    ready = true;
    if (attachment)
        func_00269820(attachment);
}
