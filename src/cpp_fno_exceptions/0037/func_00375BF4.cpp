// func_00375BF4: appends the item to the list kept under the given name, creating the list when the name is new.
// func_00375B04 = compares the name with two fixed names (without a result), func_005D8BF4 = map::find,
// func_005D8CAC = lower_bound, func_005D9468 = _Rb_tree_iterator(node), func_005D956C = the iterator copy ctor left
// out of line for the by-value hint, func_005D8D2C = insert_unique(hint, v), func_005D9428 = ~pair,
// func_005D94A0 = the out-of-line operator[], func_005D8E94 and func_005D8FF0 = vector::_M_insert_aux.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct Rep {
    size_t len, cap;
    s32 ref;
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

struct String : Str {
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

struct Item;
/* The list allocator is a type of its own, so its temporary has a stack slot of its own. */
struct ListAlloc {
    ListAlloc() throw() {}
    ListAlloc(const ListAlloc &) throw() {}
    char pad;
} __attribute__((aligned(16)));
template <class T> struct VecBase {
    T *start, *finish, *limit;
    VecBase(const ListAlloc &) : start(0), finish(0), limit(0) {}
};
template <class T> struct Vec : VecBase<T> {
    Vec(const ListAlloc &a = ListAlloc()) : VecBase<T>(a) {}
};
typedef Vec<Item *> List;

struct Node { s32 color; Node *parent, *left, *right; Str key; List *val; };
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
Iter func_005D8BF4(Map *m, const String &k) throw();
Iter func_005D8CAC(Map *m, const String &k) throw();
Iter func_005D9468(Node *n) throw();
Iter func_005D956C(const Iter &o) throw();
Iter func_005D8D2C(Map *m, const Iter &pos, const Pair &v) throw();
void func_005D9428(Pair *p) throw();
List *&func_005D94A0(Map *m, const String &k) throw();
void func_005D8E94(Vec<List *> *v, List **pos, List *const &x) throw();
void func_005D8FF0(List *v, Item **pos, Item *const &x) throw();
}

struct Pair {
    Str first;
    List *second;
    Pair(const String &k, List *const &v) { func_00626FB0((String *)&first, &k); second = v; }
    ~Pair() { func_005D9428(this); }
};

struct Tree {
    Node *header;
    size_t count;
    Iter insert_unique(const Iter &pos, const Pair &v) { return func_005D8D2C((Map *)this, func_005D956C(pos), v); }
};
struct Map {
    Tree t;
    size_t pad;
    Iter find(const String &k) { return func_005D8BF4(this, k); }
    Iter end() { return Iter(t.header); }
    Iter end_call() { return func_005D9468(t.header); }
    Iter lower_bound(const String &k) { return func_005D8CAC(this, k); }
    Iter insert(Iter pos, const Pair &v) { return t.insert_unique(pos, v); }
};

static inline List *&index(Map &m, const String &k)
{
    Iter i = m.lower_bound(k);
    bool missing;
    if ((missing = (i == m.end_call() || k < i.node->key)))
        i = m.insert(i, Pair(k, 0));
    return i.node->val;
}

inline void *operator new(size_t, void *p) throw() { return p; }
static inline void push_back(List *v, Item *const &x)
{
    if (v->finish != v->limit) {
        new (v->finish) Item *(x);
        ++v->finish;
    } else {
        func_005D8FF0(v, v->finish, x);
    }
}

/* Lists by name, and every list in order of creation. */
struct Table {
    Map names;
    Vec<List *> lists;
};
struct Registry {
    void *pad;
    Table *table;
};
struct Name { u128 a, b; };

extern "C" void func_00375B04(Registry *self, Name &name) throw();

extern "C" void func_00375BF4(Registry *self, const Name &name, Item *item)
{
    Name copy = name;
    func_00375B04(self, copy);
    String key((const char *)&copy);
    if (self->table->names.find(key) == self->table->names.end()) {
        List *list = new List;
        index(self->table->names, key) = list;
        /* vector::push_back. matching device: test the vector through its owner and pass it by its own address. */
        Table *table = self->table;
        Vec<List *> *lists = &table->lists;
        if (table->lists.finish != table->lists.limit) {
            new (table->lists.finish) List *(list);
            ++table->lists.finish;
        } else {
            func_005D8E94(lists, table->lists.finish, list);
        }
    }
    push_back(func_005D94A0(&self->table->names, key), item);
}
