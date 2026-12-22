#include "common.h"

/* Drops keys from the front of a parameter track while the following key's time is <= time. The pieces of
   std::vector and its iterator are written out; layouts and names are inferred from the accesses. */
struct Key {
    f32 time;
    u128 value;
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

struct ParamTrack {
    s32 pad;
    Key *start;
    Key *finish;
    KeyIterator begin() { return KeyIterator(start); }
    KeyIterator end() { return KeyIterator(finish); }
    KeyIterator erase(KeyIterator position)
    {
        if (position + 1 != end())
            copy(position + 1, end(), position);
        --finish;
        return position;
    }
};

extern "C" void func_002604AC(ParamTrack *track, f32 time)
{
    KeyIterator key = track->begin();
    while (key != track->end()) {
        KeyIterator next = key;
        ++next;
        if (next == track->end())
            return;
        if (!(next->time <= time))
            return;
        key = track->erase(key);
    }
}
