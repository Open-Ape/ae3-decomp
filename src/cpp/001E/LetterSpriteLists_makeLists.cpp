// LetterSpriteLists_makeLists: fills the std::vector<X *> at this+4 with 200 new objects, each holding an empty std::list
// (GCC 3.2 libstdc++: malloc_alloc header node, push_back with LetterSpriteLists_insert = _M_insert_aux).
typedef unsigned int size_t;

extern "C" {
void *operator_new(size_t) throw();
void *malloc(size_t) throw();
void *malloc_alloc_oom_malloc(size_t) throw();
}

inline void *operator new(size_t, void *p) throw() { return p; }

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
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

// The Japanese version has an empty std::vector in each object.
template <class _Tp, class _Alloc = allocator<_Tp> >
struct vector {
    _Tp *_M_start, *_M_finish, *_M_end_of_storage;
    explicit vector(const _Alloc & = _Alloc()) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

struct Obj {
#ifdef VERSION_SCPS_15096
    vector<int> l;
#else
    list<int> l;
#endif
    static void *operator new(size_t n) { return operator_new(n); }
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
extern "C" void LetterSpriteLists_insert(ObjVector *v, iterator __position, const _Tp &__x) throw();

struct ObjVector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
#ifdef VERSION_SCPS_15096
    // matching device: the two pointers are read through their addresses, which keeps the offsets from the owner.
    _Tp **finish() { return &_M_finish; }
    _Tp **limit() { return &_M_end_of_storage; }
    void push_back(const _Tp &__x) {
        _Tp *__f = *finish();
        if (__f != *limit()) {
            new (__f) _Tp(__x);
            *finish() = __f + 1;
        } else
            LetterSpriteLists_insert(this, iterator(__f), __x);
    }
#else
    void push_back(const _Tp &__x) {
        _Tp *__f = _M_finish;
        if (__f != _M_end_of_storage) {
            new (__f) _Tp(__x);
            _M_finish = __f + 1;
        } else
            LetterSpriteLists_insert(this, iterator(__f), __x);
    }
#endif
};

struct Owner {
    int f0;
    ObjVector v;
};

extern "C" void LetterSpriteLists_makeLists(Owner *self)
{
    for (int i = 199; i >= 0; i--) {
        self->v.push_back(new Obj);
    }
}
