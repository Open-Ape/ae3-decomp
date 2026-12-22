/* Drops one reference to an id: a slot loses a count, an id still waiting in the queue is erased from it. */
#include "common.h"

extern "C" void *memmove(void *, const void *, u32);

struct Slot { s32 id, count, state; };

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    s32 &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const s32 &n) const { return __normal_iterator(_M_current + n); }
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<s32 *> iterator;
inline bool operator!=(const iterator &a, const iterator &b) { return a.base() != b.base(); }

inline s32 *copy_trivial(const s32 *first, const s32 *last, s32 *result)
{
    memmove(result, first, sizeof(s32) * (last - first));
    return result + (last - first);
}
inline iterator copy(iterator first, iterator last, iterator result)
{
    return iterator(copy_trivial(first.base(), last.base(), result.base()));
}

/* std::vector<int>; erase is inlined here. */
struct IVec {
    s32 *_M_start, *_M_finish, *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator pos)
    {
        if (pos + 1 != end())
            copy(pos + 1, end(), pos);
        --_M_finish;
        return pos;
    }
};

struct Loader {
    u8 pad0[0x18];
    IVec queue;
    u8 pad24[0x10];
    Slot *slots;
};

extern "C" {
s32 func_0024EFCC(Loader *self, s32 id);

bool func_0024F1D8(Loader *self, s32 id)
{
    s32 i = func_0024EFCC(self, id);
    if (i < 0) {
        for (iterator it = self->queue.begin(); it != self->queue.end(); ++it) {
            if (*it == id) {
                self->queue.erase(it);
                return true;
            }
        }
        return false;
    }
    self->slots[i].count--;
    return true;
}
}
