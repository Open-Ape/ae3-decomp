#include "common.h"
typedef unsigned int size_t;
#ifdef VERSION_SCPS_15096
extern "C" { void OnceAllocator_construct(void *) throw(); s32 FontMap_clear(void *) throw(); }
#else
extern "C" { void OnceAllocator_construct(void *, s32) throw(); s32 FontMap_clear(void *) throw(); }
#endif
#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *operator_new(size_t) throw();
void *malloc(size_t) throw();
void *malloc_alloc_oom_malloc(size_t) throw();
void *malloc_alloc_allocate(size_t) throw();
void MetricsMap_construct(void *) throw();
}

enum _Rb_tree_color { _S_rb_tree_red = 0, _S_rb_tree_black = 1 };

template <class _Val>
struct Node {
    _Rb_tree_color _M_color;
    Node *_M_parent;
    Node *_M_left;
    Node *_M_right;
    _Val _M_value_field;
};

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
};

struct default_alloc {
    static void *allocate(size_t __n) { return malloc_alloc_allocate(__n); }
};

template <class _Alloc>
struct allocator {
    allocator() throw() {}
    allocator(const allocator &) throw() {}
};

template <class _Val, class _Alloc>
struct _Rb_tree_alloc_base {
    typedef allocator<_Alloc> allocator_type;
    _Rb_tree_alloc_base(const allocator_type &) : _M_header(0) {}
    Node<_Val> *_M_header;
    Node<_Val> *_M_get_node() { return (Node<_Val> *)_Alloc::allocate(sizeof(Node<_Val>)); }
};

template <class _Val, class _Alloc>
struct _Rb_tree_base : public _Rb_tree_alloc_base<_Val, _Alloc> {
    typedef _Rb_tree_alloc_base<_Val, _Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;
    _Rb_tree_base(const allocator_type &__a) : _Base(__a) { this->_M_header = this->_M_get_node(); }
};

struct less {
};

template <class _Val, class _Alloc>
struct _Rb_tree : protected _Rb_tree_base<_Val, _Alloc> {
    typedef _Rb_tree_base<_Val, _Alloc> _Base;
    typedef typename _Base::allocator_type allocator_type;
    size_t _M_node_count;
    less _M_key_compare;

    _Rb_tree(const less &__comp, const allocator_type &__a)
        : _Base(__a), _M_node_count(0), _M_key_compare(__comp) { _M_empty_initialize(); }
    void _M_empty_initialize() {
        this->_M_header->_M_color = _S_rb_tree_red;
        this->_M_header->_M_parent = 0;
        this->_M_header->_M_left = this->_M_header;
        this->_M_header->_M_right = this->_M_header;
    }
};

template <class _Val, class _Alloc>
struct map {
    typedef typename _Rb_tree<_Val, _Alloc>::allocator_type allocator_type;
    _Rb_tree<_Val, _Alloc> _M_t;
    map() : _M_t(less(), allocator_type()) {}
    void clear() { FontMap_clear(&_M_t); }
};

struct V {
    s32 a;
    void *b;
};

struct Pool {
    u8 pad[0x10];
#ifdef VERSION_SCPS_15096
    Pool() { OnceAllocator_construct(this); }
#else
    Pool(s32 n) { OnceAllocator_construct(this, n); }
#endif
    static void *operator new(size_t n) { return operator_new(n); }
};

struct Mgr {
    s32 flag;
#ifdef VERSION_SCPS_15096
    map<V, malloc_alloc> m;
    Pool *p10;
    void *p14;
    Mgr() : p10(new Pool), p14(0) {}
#else
    map<V, default_alloc> m;
    Pool *p10;
    Pool *p14;
    Pool *p18;
    Pool *p1C;
    Pool *p20;
    Pool *p24;
    Mgr() {
        p10 = new Pool(0x1570);
        p14 = new Pool(0x1780);
        p18 = new Pool(0xE48);
        p1C = new Pool(0x207C);
        p20 = new Pool(0x1C04);
        p24 = new Pool(0x203D0);
    }
#endif
    static void *operator new(size_t n) { return operator_new(n); }
};

extern "C" Mgr *D_0063F96C;

/* Makes the empty table of fonts and the buffers of fixed size into which the font files are read, at the start. */
extern "C" void fonts_create(void)
{
#ifdef VERSION_SCPS_15096
    D_0063F96C = new Mgr;
    D_0063F96C->m.clear();
#else
    Mgr *p = new Mgr;
    D_0063F96C = p;
    p->m.clear();
#endif
    D_0063F96C->flag = 1;
}
