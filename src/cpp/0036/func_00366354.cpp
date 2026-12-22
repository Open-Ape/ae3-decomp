// func_00366354: map[std::string(D_00714AE8)] = true (operator[] inlined), then map[std::string(D_00714B00)] = true
// through the out-of-line operator[] (func_005B7E24) on the std::map<std::string, bool> D_00698188.
// func_005B7704 = lower_bound, func_005B7784 = insert_unique(hint, v); func_005B7EF0 = the iterator copy ctor that
// was left out of line for the by-value hint (TIter, config/cpp_symbols.txt); func_00626FB0 = string copy
// ctor, func_005B7DE4 = ~pair.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { size_t len, cap; s32 ref; };
struct String;

extern "C" {
extern char D_00714AE8[];
extern char D_00714B00[];
s32 memcmp(const void *a, const void *b, size_t n) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const String &str) const
    {
        size_t size = this->size();
        size_t osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
} __attribute__((aligned(16)));

struct Key { char *p; };
static inline bool operator<(const String &a, const Key &b) { return a.compare((const String &)b) < 0; }

struct Node { s32 color; Node *parent, *left, *right; Key key; bool val; };
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
static inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Map;
struct TIter { Node *node; TIter(const TIter &o) throw(); };
extern "C" {
void func_005B7704(Iter *ret, Map *m, const String *k) throw();
Iter func_005B7784(Map *m, struct TIter pos, const struct Pair &v) throw();
void func_005B7DE4(struct Pair *p) throw();
bool *func_005B7E24(Map *m, const String *k) throw();
}

struct Pair {
    Key first;
    bool second;
    Pair(const String &k, const bool &v) { func_00626FB0((String *)&first, &k); second = v; }
    ~Pair() { func_005B7DE4(this); }
};


struct Tree {
    Node *header;
    size_t count;
    Iter insert_unique(const TIter &pos, const Pair &v) { return func_005B7784((Map *)this, pos, v); }
};

struct Map {
    Tree t;
    Iter end() { return Iter(t.header); }
    Iter lower_bound(const String &k) { Iter r; func_005B7704(&r, this, &k); return r; }
    Iter insert(Iter pos, const Pair &v) { return t.insert_unique(*(TIter *)&pos, v); }
};

extern "C" Map D_00698188;

static inline bool &index(const String &k)
{
    Iter i = D_00698188.lower_bound(k);
    bool ok;
    if ((ok = (i == D_00698188.end() || k < i.node->key)))
        i = D_00698188.insert(i, Pair(k, bool()));
    return i.node->val;
}

static inline bool &index2(const String &k) { return *func_005B7E24(&D_00698188, &k); }

extern "C" void func_00366354(void)
{
    index(String(D_00714AE8)) = true;
    index2(String(D_00714B00)) = true;
}
