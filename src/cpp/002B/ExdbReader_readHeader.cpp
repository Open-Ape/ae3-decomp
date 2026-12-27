// ExdbReader_readHeader: parse a text table held as std::vector<std::string> lines (+0xC): line 1 split on ':' gives the
// name (+0x18) and two counts; then one 0x34-byte entry per line (char, name, value) pushed into a vector<T*> (+0x28)
// and registered in a map<string, T*> (+0x34); the last two lines give +0x24 and +0x4 (= +0x0 + value).
// GCC 3.2 libstdc++ shapes (vector::at with std_throw_out_of_range as __throw_out_of_range, COW string c_str/at/compare,
// map::operator[] inlined). The out-of-line ~pair (pair_destruct_ExdbColumn) and _Rb_tree_iterator copy ctor (tree_copyIterator_ExdbColumn)
// are mapped in config/cpp_symbols.txt. The end iterator is copied then decremented (it -= 2) like retail.
#include "common.h"
typedef unsigned int size_t;

extern "C" char D_006F8E18[];
extern "C" char D_006F8E20[];
extern "C" char D_0072BFB4;
extern "C" s32 std_throw_out_of_range(const char *) throw();
extern "C" s32 atoi(const char *) throw();
extern "C" void *operator_new(size_t) throw();
extern "C" s32 memcmp(const void *a, const void *b, size_t n) throw();

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Rep;
struct Str;
extern "C" void string_constructCopy(Str *a, const Str *b) throw();
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();
extern "C" void string_M_leak_hard(Str *a) throw();
extern "C" Str *string_assign(Str *a, const Str &b) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    size_t len, cap;
    s32 ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
    bool is_leaked() const { return ref < 0; }
    void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider() {}
    Hider(char *d, const Alloc &) : p(d) {}
    ~Hider() { allocator_destruct_base_Char(this); }
};
struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str(const Str &o) { string_constructCopy(this, &o); }
    char *_M_data() const { return h.p; }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
    Str &operator=(const Str &o) { string_assign(this, o); return *this; }
    size_t size() const { return rep()->len; }
    const char *data() const { return _M_data(); }
    const char *c_str() const { _M_data()[size()] = D_0072BFB4; return _M_data(); }
    void leak() { if (!rep()->is_leaked()) string_M_leak_hard(this); }
    char &at(size_t n)
    {
        if (n >= size())
            std_throw_out_of_range(D_006F8E20);
        leak();
        return _M_data()[n];
    }
    s32 compare(const Str &str) const
    {
        size_t sz = size();
        size_t osz = str.size();
        s32 r = memcmp(_M_data(), str.data(), min(sz, osz));
        if (!r)
            r = sz - osz;
        return r;
    }
};
inline bool operator<(const Str &a, const Str &b) { return a.compare(b) < 0; }

extern "C" void vector_destroyPointers_String(Str *a, Str *b, s32 c) throw();
extern "C" void StringVector_free(Str *a, s32 n) throw();

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    __normal_iterator operator-(const int &__n) const { return __normal_iterator(_M_current - __n); }
    __normal_iterator &operator--() { --_M_current; return *this; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator-=(const int &__n) { _M_current -= __n; return *this; }
    Str &operator[](const int &__n) const { return _M_current[__n]; }
    Str &operator*() const { return *_M_current; }
};
typedef __normal_iterator<Str *> SIter;
inline int operator-(const SIter &a, const SIter &b) { return a.base() - b.base(); }

struct Vec {
    Str *start, *finish, *eos;
    SIter begin() { return SIter(start); }
    SIter end() { return SIter(finish); }
    Str *endp() { return finish; }
    size_t size() { return size_t(end() - begin()); }
    Str &operator[](size_t n) { return *(begin() + n); }
    Str &back() { return *(end() - 1); }
    Str &at(size_t n)
    {
        if (n >= size())
            std_throw_out_of_range(D_006F8E18);
        return (*this)[n];
    }
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
};

extern "C" Vec text_split(Str s, s32 c) throw();

struct Obj {
    u8 c;
    Str name;
    s32 val;
    u8 pad[0x34 - 0xC];
    static void *operator new(size_t n) { return operator_new(n); }
};

inline void *operator new(size_t, void *p) throw() { return p; }

template <class T1, class T2> inline void _Construct(T1 *p, const T2 &value) { new ((void *)p) T1(value); }

struct PIter {
    Obj **cur;
    explicit PIter(Obj **const &p) : cur(p) {}
};

struct PVec {
    Obj **start, **finish, **eos;
    Obj **&fin() { return finish; }
    Obj **&eosr() { return eos; }
    PIter end() { return PIter(finish); }
    void push_back(Obj *const &x);
};
extern "C" void vector_insert_ExdbColumn(PVec *v, PIter pos, Obj *const &x) throw();
inline void PVec::push_back(Obj *const &x)
{
    if (fin() != eosr()) {
        _Construct(fin(), x);
        ++fin();
    } else
        vector_insert_ExdbColumn(this, end(), x);
}

struct Value {
    Str first;
    Obj *second;
    Value(const Str &k, Obj *const &v) : first(k), second(v) {}
    ~Value() throw();
};

struct Node {
    s32 color;
    Node *parent;
    Node *left;
    Node *right;
    Value value;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) throw();
    Value &operator*() const { return node->value; }
    Value *operator->() const { return &node->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less { bool operator()(const Str &a, const Str &b) const { return a < b; } };

struct Tree {
    Node *header;
    size_t count;
    Less comp;
};
extern "C" Iter tree_lowerBound_ExdbColumn(Tree *t, const Str &k) throw();
extern "C" Iter tree_insertNear_ExdbColumn(Tree *t, Iter pos, const Value &v) throw();

struct Map {
    Tree t;
    Iter lower_bound(const Str &k) { return tree_lowerBound_ExdbColumn(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return tree_insertNear_ExdbColumn(&t, pos, v); }
    Obj *&operator[](const Str &k)
    {
        Iter i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(Iter(i.node), Value(k, (Obj *)0));
        return (*i).second;
    }
};

struct Self {
    s32 x0;
    s32 x4;
    s32 x8;
    Vec lines;
    Str name;
    size_t count;
    s32 x20;
    s32 x24;
    PVec objs;
    Map map;
};

extern "C" void ExdbReader_readHeader(Self *self)
{
    Str &l1 = self->lines.at(1);
    Str &name = self->name;
    Vec v = text_split(l1, ':');
    name = v.at(1);
    self->count = atoi(v.at(2).c_str());
    self->x20 = atoi(v.at(3).c_str());
    for (size_t i = 0; i < self->count; i++) {
        Obj *o = new Obj;
        Vec w = text_split(self->lines.at(i + 2), ':');
        o->c = w.at(0).at(0);
        o->name = w.at(2);
        o->val = atoi(w.at(1).c_str());

        self->objs.push_back(o);
        self->map[o->name] = o;
    }
    SIter it = self->lines.end();
    it -= 2;
    {
        Vec w = text_split(*it, ':');
        self->x24 = atoi(w.at(1).c_str());
    }
    {
        Vec w = text_split(*++it, ':');
        self->x4 = self->x0 + atoi(w.at(1).c_str());
    }
}
