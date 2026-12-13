typedef unsigned int size_t;

extern "C" {
void *malloc(size_t) throw();
void *func_0044E280(size_t) throw();
}

inline void *operator new(size_t, void *p) throw() { return p; }

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = func_0044E280(__n);
        return __result;
    }
};

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};

template <class _Tp>
struct _List_node : public _List_node_base {
    _Tp _M_data;
};

template <class _Tp>
struct allocator {
    allocator() throw() {}
    allocator(const allocator &) throw() {}
};

template <class _Tp, class _Alloc>
struct _List_base {
    typedef _Alloc allocator_type;
    _List_node<_Tp> *_M_node;
    _List_node<_Tp> *_M_get_node() { return (_List_node<_Tp> *)malloc_alloc::allocate(sizeof(_List_node<_Tp>)); }
    _List_base(const allocator_type &) {
        _M_node = _M_get_node();
        _M_node->_M_next = _M_node;
        _M_node->_M_prev = _M_node;
    }
};

template <class _Tp, class _Alloc = allocator<_Tp> >
struct list : protected _List_base<_Tp, _Alloc> {
    typedef _List_base<_Tp, _Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;
    explicit list(const allocator_type &__a = allocator_type()) : _Base(__a) {}
};

struct Obj {
    list<int> l;
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef Obj *_Tp;
typedef __normal_iterator<_Tp *> iterator;

struct ObjVector;
extern "C" void func_004C5B1C(ObjVector *v, iterator __position, const _Tp &__x) throw();

struct ObjVector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x) {
        _Tp *__f = _M_finish;
        if (__f != _M_end_of_storage) {
            new (__f) _Tp(__x);
            _M_finish = __f + 1;
        } else
            func_004C5B1C(this, iterator(__f), __x);
    }
};

struct Owner {
    int f0;
    char pad[0x1404];
    int f1408, f140C, f1410, f1414, f1418, f141C;
    ObjVector v;
    static void init(Owner *self, const allocator<Obj *> &a = allocator<Obj *>()) {
        self->v._M_start = 0;
        self->v._M_finish = 0;
        self->v._M_end_of_storage = 0;
    }
};

extern "C" void func_001DE63C(Owner *self)
{
    self->f1410 = 0;
    self->f1414 = 0;
    Owner::init(self);
    self->f0 = 0;
    self->f140C = 0;
    self->f1408 = 0;
    for (int i = 99; i >= 0; i--) {
        self->v.push_back(new Obj);
    }
}
