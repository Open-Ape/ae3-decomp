// luaParam_setNumber: sets the float entry D_00745168 + key of the global std::map<std::string, Entry *> D_00745158,
// but only when the key is missing (operator[] inlined).
// string_concat = operator+(const string &, const string &), tree_find_LuaParam = map::find, tree_lowerBound_LuaParam = lower_bound,
// tree_makeIterator_LuaParam = _Rb_tree_iterator(node), tree_copyIterator_LuaParam = the iterator copy ctor left out of line for the by-value
// hint, tree_insertNear_LuaParam = insert_unique(hint, v), pair_destruct_LuaParam = ~pair, D_00772900 = the empty string's _Rep.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_concat(String *ret, const String *a, const String *b) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
void string_Rep_M_destroy(Rep *r, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern Rep D_00772900;
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    size_t len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
    char *refcopy() { ++ref; return (char *)(this + 1); }
};

struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const Str &str) const
    {
        size_t size = this->size();
        size_t osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
};
static inline bool operator<(const Str &a, const Str &b) { return a.compare(b) < 0; }

/* The key temporary: its ~basic_string has _M_dispose inlined. */
struct TmpString : Str {
    TmpString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString((String *)this, s, &a); }
    ~TmpString()
    {
        Alloc a;
        rep()->dispose(&a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char((String *)this);
    }
} __attribute__((aligned(16)));

struct String : Str {
    String(const String &a, const TmpString &b) { string_concat(this, &a, (const String *)&b); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

struct Name {
    char *p;
    Name(const Alloc &a = Alloc()) { p = D_00772900.refcopy(); allocator_destruct_Char((Alloc *)&a); }
};
struct Entry {
    s32 type;
    f32 value;
    u8 flag;
    Name name;
    Entry(s32 t, f32 v) : type(t), value(v) {}
};

struct Node { s32 color; Node *parent, *left, *right; Str key; Entry *val; };
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct Pair;
extern "C" {
Iter tree_find_LuaParam(Map *m, const String &k) throw();
Iter tree_lowerBound_LuaParam(Map *m, const String &k) throw();
Iter tree_makeIterator_LuaParam(Node *n) throw();
Iter tree_copyIterator_LuaParam(const Iter &o) throw();
Iter tree_insertNear_LuaParam(Map *m, const Iter &pos, const Pair &v) throw();
void pair_destruct_LuaParam(Pair *p) throw();
}

struct Pair {
    Str first;
    Entry *second;
    Pair(const String &k, Entry *const &v) { string_constructCopy((String *)&first, &k); second = v; }
    ~Pair() { pair_destruct_LuaParam(this); }
};

struct Tree {
    Node *header;
    size_t count;
    Iter insert_unique(const Iter &pos, const Pair &v) { return tree_insertNear_LuaParam((Map *)this, tree_copyIterator_LuaParam(pos), v); }
};
struct Map {
    Tree t;
    Iter find(const String &k) { return tree_find_LuaParam(this, k); }
    Iter end() { return Iter(t.header); }
    Iter end_call() { return tree_makeIterator_LuaParam(t.header); }
    Iter lower_bound(const String &k) { return tree_lowerBound_LuaParam(this, k); }
    Iter insert(Iter pos, const Pair &v) { return t.insert_unique(pos, v); }
};
extern "C" Map D_00745158;
extern "C" String D_00745168;

static inline Entry *&index(Map &m, const String &k)
{
    Iter i = m.lower_bound(k);
    bool missing;
    if ((missing = (i == m.end_call() || k < i.node->key)))
        i = m.insert(i, Pair(k, 0));
    return i.node->val;
}

extern "C" void luaParam_setNumber(const char *key, f32 value)
{
    String k(D_00745168, TmpString(key));
    if (D_00745158.find(k) == D_00745158.end())
        index(D_00745158, k) = new Entry(2, value);
}
