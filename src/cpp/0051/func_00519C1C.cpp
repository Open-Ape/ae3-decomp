#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: pceqw result reduction */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _I, typename _R>
inline bool operator!=(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() != b.base(); }
typedef __normal_iterator<Name **, Name *&> iterator;

struct Vec_00519C1C {
    Name **_M_start;
    Name **_M_finish;
    Name **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Obj_00519C1C {
    u8 pad0[0xC];
    Vec_00519C1C names;
};

extern "C" s32 func_00519C1C(Obj_00519C1C *self, const Name &key)
{
    s32 i = 0;
    for (iterator it = self->names.begin(); it != self->names.end(); ++it) {
        if (**it == key) {
            return i;
        }
        i++;
    }
    return -1;
}
