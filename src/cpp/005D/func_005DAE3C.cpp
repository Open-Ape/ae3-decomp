#include "common.h"
typedef unsigned int size_t;

namespace std {
void __throw_out_of_range(const char *);
}

extern "C" char D_00718438[];
/* list<int>::_M_create_node, out of line in the game */
extern "C" void *func_005DBEE0(void *, const void *);

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
template <class _Tp>
struct _List_node : _List_node_base {
    _Tp _M_data;
};
struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *__x) : _M_node(__x) {}
    _List_iterator_base() {}
};
template <class _Tp>
struct _List_iterator : _List_iterator_base {
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const _List_iterator &__x) : _List_iterator_base(__x._M_node) {}
};
template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp> iterator;
    _Node *_M_node;
    _Node *_M_create_node(const _Tp &__x) { return (_Node *)func_005DBEE0(this, &__x); }
    iterator end() { return _M_node; }
    iterator insert(iterator __position, const _Tp &__x)
    {
        _Node *__tmp = _M_create_node(__x);
        __tmp->_M_next = __position._M_node;
        __tmp->_M_prev = __position._M_node->_M_prev;
        __position._M_node->_M_prev->_M_next = __tmp;
        __position._M_node->_M_prev = __tmp;
        return __tmp;
    }
    void push_back(const _Tp &__x) { insert(end(), __x); }
};

template <class _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    size_t size() const { return size_t(_M_finish - _M_start); }
    _Tp &operator[](size_t __n) { return *(_M_start + __n); }
    void _M_range_check(size_t __n) const
    {
        if (__n >= size())
            std::__throw_out_of_range(D_00718438);
    }
    _Tp &at(size_t __n)
    {
        _M_range_check(__n);
        return (*this)[__n];
    }
};

struct Slot {
    u8 pad0[0xA0];
    u128 value;
};

struct Table {
    u8 pad0[0x58];
    s32 base;
    vector<Slot *> slots;
    list<s32> used;
};

extern "C" s32 func_0037A8AC(s32);

/* Records index - base in the used list and stores the value in that slot (vector::at range check). */
extern "C" void func_005DAE3C(Table *self, s32 key, s32, s32 index, u128 value)
{
    if (func_0037A8AC(key) == 0)
        return;
    if (index < self->base)
        return;
    s32 n = index - self->base;
    self->used.push_back(n);
    self->slots.at(n)->value = value;
}
