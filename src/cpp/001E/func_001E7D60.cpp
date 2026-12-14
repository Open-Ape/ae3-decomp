// func_001E7D60: constructor beside func_001E7F4C; the node holds a COW string (assigned through an inlined
// basic_string::assign) and an empty map whose header comes from malloc_alloc (GCC 3.2 libstdc++).
#include "common.h"

inline void *operator new(unsigned int, void *p) { return p; }

typedef unsigned int size_t;
extern "C" {
size_t strlen(const char *);
void *memcpy(void *d, const void *s, size_t n);
void *memmove(void *d, const void *s, size_t n);
void *malloc(size_t) throw();
void *func_0044E280(size_t) throw();
void _ZSt20__throw_length_errorPKc(const char *);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern char D_006DBA48[];
}

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void func_00626C70(Alloc *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

template <class T> struct less_ { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep {
    u32 len, cap; s32 ref;
    bool is_shared() const { return ref > 0; }
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &a);
};
extern "C" void func_00626F38(Hider *h, char *d, const Alloc &a) throw();
inline Hider::Hider(char *d, const Alloc &a) { func_00626F38(this, d, a); }
struct Str;
extern "C" Str &func_0049C0A4(Str *self, char *i1, char *i2, const char *k1, const char *k2);
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return h.p; }
    Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            _ZSt20__throw_length_errorPKc(D_006DBA48);
        if (rep()->is_shared() || less_<const char *>()(s, data()) || less_<const char *>()(data() + size(), s))
            return func_0049C0A4(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
    Str &operator=(const char *s) { return assign(s, strlen(s)); }
};

enum _Rb_tree_color { _S_rb_tree_red = 0, _S_rb_tree_black = 1 };

struct RbNode {
    _Rb_tree_color _M_color;
    RbNode *_M_parent;
    RbNode *_M_left;
    RbNode *_M_right;
    s32 _M_value_field[2];
};

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = func_0044E280(__n);
        return __result;
    }
};

struct allocator {
    allocator() throw() {}
    allocator(const allocator &) throw() {}
};

struct _Rb_tree_alloc_base {
    typedef allocator allocator_type;
    _Rb_tree_alloc_base(const allocator_type &) : _M_header(0) {}
    RbNode *_M_header;
    RbNode *_M_get_node() { return (RbNode *)malloc_alloc::allocate(sizeof(RbNode)); }
};

struct _Rb_tree_base : public _Rb_tree_alloc_base {
    _Rb_tree_base(const allocator_type &__a) : _Rb_tree_alloc_base(__a) { this->_M_header = this->_M_get_node(); }
};

struct less {};

struct _Rb_tree : protected _Rb_tree_base {
    void *_M_node_count; /* typed as a pointer: its zero store must stay ahead of the void * stores of a and b */
    less _M_key_compare;
    _Rb_tree(const less &__comp, const allocator_type &__a)
        : _Rb_tree_base(__a), _M_node_count(0), _M_key_compare(__comp) { _M_empty_initialize(); }
    void _M_empty_initialize() {
        this->_M_header->_M_color = _S_rb_tree_red;
        this->_M_header->_M_parent = 0;
        this->_M_header->_M_left = this->_M_header;
        this->_M_header->_M_right = this->_M_header;
    }
};

struct map {
    _Rb_tree _M_t;
    map() : _M_t(less(), allocator()) {}
};

struct Node {
    void *a;
    void *b;
    Str s;
    s32 c;
    map m;
    bool flag;
    Node() : c(0) {}
};

struct Obj {
    void *vt;
    s32 pad[4];
    void *node;
};

extern "C" {
extern char D_006AD5A8[];
s32 func_003705AC(void);
void func_001EF084(void *self, s32 a);
void *func_0041B800(size_t size);
void func_001E7D10(Obj *self);
}

extern "C" void func_001E7D60(Obj *self, void *a, void *b, const char *name)
{
    Node *p;

    func_001EF084(self, func_003705AC());
    self->vt = D_006AD5A8;
    p = new (func_0041B800(sizeof(Node))) Node;
    p->b = b;
    p->a = a;
    p->flag = 0;
    self->node = p;
    p->s = name;
    func_001E7D10(self);
}
