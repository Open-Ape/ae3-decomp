#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *malloc(size_t) throw();
void *malloc_alloc_oom_malloc(size_t) throw();
void *malloc_alloc_allocate(size_t) throw();
void allocator_destruct_Char(void *) throw();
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
};

struct V1 {
    s32 a;
    s32 b;
};

struct V2 {
    s32 a;
    s32 b;
};

struct EmptyRep { s32 size, capacity, refs; char chars[1]; };
extern EmptyRep D_00772900;
struct StringAlloc {
    StringAlloc() {}
    ~StringAlloc() { allocator_destruct_Char(this); }
};
/* matching device: keep the allocator at sp+16 within the temporary storage
   used by the string and both maps. The surrounding bytes are unused. */
struct StringTemp {
    u8 prefix[16];
    StringAlloc alloc;
    u8 suffix[16];
};
struct String {
    char *data;
    String(const StringTemp & = StringTemp()) {
        EmptyRep *rep = &D_00772900;
        data = rep->chars;
        rep->refs++;
    }
};

/* Layout inferred from the empty string and the two map headers. */
struct Holder {
    s32 value;
    u8 pad[8];
    void *fieldC, *field10;
    f32 field14;
    String text;
    u8 pad1C[12];
    s32 x, y, z;
    map<V1, malloc_alloc> m1;
    map<V2, default_alloc> m2;
    Holder() : fieldC(0), field10(0), field14(0), x(0), y(0), z(0) { value = 0; }
};

/* matching device: placement construction without throw() preserves the entry sequence. */
inline void *operator new(size_t, void *ptr) { return ptr; }
/* Makes an empty reader for exdb files; copy for derived classes, which nothing calls. */
extern "C" void ExdbReader_construct_base(Holder *p)
{
    new (p) Holder;
}
