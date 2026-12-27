#include "common.h"

struct Elem5095E8 {
    u8 pad[0x18];
};

extern "C" void vector_destruct_base_DrawListTexture(Elem5095E8 *);

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    Elem5095E8 &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Elem5095E8 *> iterator;

/* Frees the texture numbers of a range of texture groups. */
extern "C" void vector_destroyRange_DrawListGroup(iterator first, iterator last) {
    for (; first != last; ++first) {
        vector_destruct_base_DrawListTexture(&*first);
    }
}
