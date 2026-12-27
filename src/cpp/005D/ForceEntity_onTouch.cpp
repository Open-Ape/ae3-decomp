#include "game/entity/ForceEntity.h"
typedef unsigned int size_t;

namespace std {
void __throw_out_of_range(const char *);
}

extern "C" char D_00718438[];
/* list<int>::_M_create_node, out of line in the game */
extern "C" void *list_createNode_ForceTouch(void *, const void *);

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
    _Node *_M_create_node(const _Tp &__x) { return (_Node *)list_createNode_ForceTouch(this, &__x); }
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

typedef vector<ForceEntitySegment *> Segments;
typedef list<s32> Touched;

extern "C" s32 entity_existsAndIsPlayer(Entity *);

/* When the player touches a segment: notes its number and where the player is (vector::at range check). */
extern "C" void ForceEntity_onTouch(ForceEntity *self, Entity *other, s32, s32 shape, u128 point)
{
    if (entity_existsAndIsPlayer(other) == 0)
        return;
    if (shape < self->firstShape)
        return;
    s32 n = shape - self->firstShape;
    ((Touched &)self->touched).push_back(n);
    ((Segments &)self->segments).at(n)->touch = point;
}
