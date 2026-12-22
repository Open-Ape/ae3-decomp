#include "common.h"

/* Drops keys from the front of a pose track while the following key's time is < time. The pieces of std::vector
   and its iterator are written out; layouts and names are inferred from the accesses. */
struct Key {
    u128 translation;
    u128 rotation;
    u128 scale;
    f32 time;
    bool step;
};

struct KeyIterator {
    Key *key;
    explicit KeyIterator(Key *const &k) : key(k) {}
    KeyIterator &operator++()
    {
        ++key;
        return *this;
    }
    KeyIterator operator+(const int &n) const { return KeyIterator(key + n); }
    Key *operator->() const { return key; }
    Key *const &base() const { return key; }
};
inline bool operator==(const KeyIterator &a, const KeyIterator &b) { return a.base() == b.base(); }
inline bool operator!=(const KeyIterator &a, const KeyIterator &b) { return !(a == b); }

template <class Input, class Output>
inline Output copyKeys(Input first, Input last, Output result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

inline KeyIterator copy(KeyIterator first, KeyIterator last, KeyIterator result)
{
    return KeyIterator(copyKeys(first.base(), last.base(), result.base()));
}

struct KeyVector {
    s32 pad;
    Key *start;
    Key *finish;
    KeyIterator begin() { return KeyIterator(start); }
    KeyIterator end() { return KeyIterator(finish); }
    bool empty() { return begin() == end(); }
    KeyIterator erase(KeyIterator position)
    {
        if (position + 1 != end())
            copy(position + 1, end(), position);
        --finish;
        return position;
    }
};

struct PoseTrack {
    u8 pad[0x20];
    KeyVector keys;
};

extern "C" void func_0025FE58(PoseTrack *track, f32 time)
{
    if (track->keys.empty())
        return;
    KeyIterator key = track->keys.begin();
    while (key != track->keys.end()) {
        KeyIterator next = key;
        ++next;
        if (next == track->keys.end())
            return;
        if (!(next->time < time))
            return;
        key = track->keys.erase(key);
    }
}
