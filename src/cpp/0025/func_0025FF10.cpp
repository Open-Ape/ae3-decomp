#include "common.h"

/* Finds the pose of a keyframe track at a given time. Layouts and names are inferred from the accesses. */
struct Pose {
    u128 translation;
    u128 rotation;
    u128 scale;
};

struct PoseKey : Pose {
    f32 time;
    bool step;
};

/* The iterator of a standard vector. `!=` is the negated `==`, which keeps the loop's end test as retail has it. */
struct KeyIterator {
    PoseKey *key;
    explicit KeyIterator(PoseKey *const &k) : key(k) {}
    KeyIterator &operator++()
    {
        ++key;
        return *this;
    }
    PoseKey &operator*() const { return *key; }
    PoseKey *operator->() const { return key; }
    PoseKey *const &base() const { return key; }
};
inline bool operator==(const KeyIterator &a, const KeyIterator &b) { return a.base() == b.base(); }
inline bool operator!=(const KeyIterator &a, const KeyIterator &b) { return !(a == b); }

struct PoseTrack {
    u8 pad[0x24];
    PoseKey *start;
    PoseKey *finish;
    KeyIterator begin() { return KeyIterator(start); }
    KeyIterator end() { return KeyIterator(finish); }
};

extern "C" {
void func_0025FD94(Pose *, const PoseKey *, const PoseKey *, f32);
s32 func_0025FF10(PoseTrack *, Pose *, bool *, f32);
}

/* Writes the pose at `time` and returns whether the track has any key for it. `stepped` (optional) tells whether the
   pose was held at the previous key instead of interpolated. */
s32 func_0025FF10(PoseTrack *track, Pose *out, bool *stepped, f32 time)
{
    if (track->start == track->finish)
        return 0;
    if (stepped)
        *stepped = false;
    if (time <= track->start->time) {
        *out = *track->start;
        return 1;
    }
    PoseKey *last = track->finish - 1;
    if (last->time <= time) {
        *out = *last;
        return 1;
    }
    KeyIterator key = track->begin();
    KeyIterator previous = key;
    while (++key != track->end()) {
        if (time <= key->time) {
            if (key->step) {
                *out = *previous;
                if (stepped)
                    *stepped = true;
                return 1;
            }
            func_0025FD94(out, &*previous, &*key, time);
            return 1;
        }
        previous = key;
    }
    return 0;
}
