// EvInterface_listen: appends the item to the list kept under the given name, creating the list when the name is new.
// EvInterface_checkEventName = compares the name with two fixed names (without a result), tree_find_EventFlagList = map::find,
// tree_lowerBound_EventFlagList = lower_bound, tree_makeIterator_EventFlagList = _Rb_tree_iterator(node), tree_copyIterator_EventFlagList = the iterator copy ctor left
// out of line for the by-value hint, tree_insertNear_EventFlagList = insert_unique(hint, v), pair_destruct_EventFlagList = ~pair,
// map_get_EventFlagList = the out-of-line operator[], vector_insert_EventFlagList and vector_insert_EventFlag = vector::_M_insert_aux.
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *d, const String *s) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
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
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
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
Iter tree_find_EventFlagList(Map *m, const String &k) throw();
Iter tree_lowerBound_EventFlagList(Map *m, const String &k) throw();
Iter tree_makeIterator_EventFlagList(Node *n) throw();
Iter tree_copyIterator_EventFlagList(const Iter &o) throw();
Iter tree_insertNear_EventFlagList(Map *m, const Iter &pos, const Pair &v) throw();
void pair_destruct_EventFlagList(Pair *p) throw();
List *&map_get_EventFlagList(Map *m, const String &k) throw();
void vector_insert_EventFlagList(Vec<List *> *v, List **pos, List *const &x) throw();
void vector_insert_EventFlag(List *v, Item **pos, Item *const &x) throw();
}

struct Pair {
    Str first;
    List *second;
    Pair(const String &k, List *const &v) { string_constructCopy((String *)&first, &k); second = v; }
    ~Pair() { pair_destruct_EventFlagList(this); }
};

struct Tree {
    Node *header;
    size_t count;
    Iter insert_unique(const Iter &pos, const Pair &v) { return tree_insertNear_EventFlagList((Map *)this, tree_copyIterator_EventFlagList(pos), v); }
};
struct Map {
    Tree t;
    size_t pad;
    Iter find(const String &k) { return tree_find_EventFlagList(this, k); }
    Iter end() { return Iter(t.header); }
    Iter end_call() { return tree_makeIterator_EventFlagList(t.header); }
    Iter lower_bound(const String &k) { return tree_lowerBound_EventFlagList(this, k); }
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
        vector_insert_EventFlag(v, v->finish, x);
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

extern "C" void EvInterface_checkEventName(Registry *self, Name &name) throw();

extern "C" void EvInterface_listen(Registry *self, const Name &name, Item *item)
{
    Name copy = name;
    EvInterface_checkEventName(self, copy);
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
            vector_insert_EventFlagList(lists, table->lists.finish, list);
        }
    }
    push_back(map_get_EventFlagList(&self->table->names, key), item);
}
