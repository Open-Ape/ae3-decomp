#include "common.h"

struct Name {
    u8 buf[0x20];
};

struct Item {
    s32 f0;
    s32 f4;
};

struct random_access_iterator_tag {};
template <class _Category, class _Tp>
struct iterator_base {};

template <typename _Iterator>
class __normal_iterator : public iterator_base<random_access_iterator_tag, Item *> {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    Item *&operator*() const { return *_M_current; }
};

template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Item **> iterator;

struct Vec {
    Item **_M_start;
    Item **_M_finish;
    Item **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Self {
    Vec items;
    f32 fC;
    f32 f10;
    s32 f14;
};

extern "C" {
void *func_002716BC(void) throw();
s32 Octaword_fromText(void *, const char *) throw();
s32 func_003713F8(void *, const Name *) throw();
s32 func_0028F224(Item *, f32 *, f32 *) throw();
s32 func_0026ED5C(s32, s32, f32) throw();
}



extern "C" void func_0028F4E4(Self *self)
{
    Name n;
    void *obj;
    u8 flag;

    obj = func_002716BC();
    Octaword_fromText(&n, "vibration_flag");
    flag = func_003713F8(obj, &n);
    for (iterator it = self->items.begin(); it != self->items.end(); ++it) {
        f32 a, b;
        func_0028F224(*it, &a, &b);
        if (!flag) {
            a = 0.0f;
            b = 0.0f;
        }
        s32 id = (*it)->f4;
        func_0026ED5C(id, 0.5f < a, b);
    }
    if (self->f14 > 0 && flag) {
        func_0026ED5C(0, 0.5f < self->f10, self->fC);
    }
}
