#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *_Znwj(size_t n);
}

struct O_001F0AE4 {
#ifdef VERSION_SCPS_15096
    char pad[0x18];
#else
    char pad[0x14];
#endif
    static void *operator new(size_t n) { return _Znwj(n); }
    O_001F0AE4(int n);
    void init(s32 a, s32 b);
};
extern "C" void func_001F0430(O_001F0AE4 *self, int n) throw();
extern "C" void func_001F04C4(O_001F0AE4 *self, s32 a, s32 b) throw();
inline O_001F0AE4::O_001F0AE4(int n) { func_001F0430(this, n); }
inline void O_001F0AE4::init(s32 a, s32 b) { func_001F04C4(this, a, b); }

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
template <class _Tp, class _Ref, class _Ptr>
struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const iterator &__x) : _List_iterator_base(__x._M_node) {}
};

extern "C" void *func_004CF67C(void *self, const void *x) throw();

template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator end() { return _M_node; }
    _Node *_M_create_node(const _Tp &__x) { return (_Node *)func_004CF67C(this, &__x); }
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

struct Owner_001F0AE4 {
    void *pad0;
    list<O_001F0AE4 *> *objs;
};

extern "C" void func_001F0AE4(Owner_001F0AE4 *self, s32 a, s32 b)
{
    O_001F0AE4 *p = new O_001F0AE4(1);
    p->init(a, b);
    self->objs->push_back(p);
}
