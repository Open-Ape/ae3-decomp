// Registers every name of the table read by exdb_getRowCount (count) / exdb_getRow (i-th name) in the
// std::map<std::string, void *> at self+0x40: map[string(name)] = name (GCC 3.2 libstdc++ operator[] shape).
// tree_lowerBound_NamedData = _Rb_tree::lower_bound, tree_insertNear_NamedData = _Rb_tree::insert_unique(iterator, const value_type &),
// tree_copyIterator_NamedData = out-of-line iterator copy, pair_destruct_NamedData = pair<const string, void *> destructor,
// string_compare = string::compare, string_constructCopy = string copy constructor.
// The mapped type is a void * (not const char *): its store may then be scheduled after the key string load.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str;
extern "C" void string_constructWithCString(Str *s, const char *str, const Alloc *a) throw();
extern "C" void string_constructCopy(Str *s, const Str *o) throw();
extern "C" void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(Str *s) throw();
extern "C" int string_compare(const Str *a, const Str *b) throw();

struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }

    ~Str()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));
struct KStr {
    char *p;
    KStr(const Str &o) { string_constructCopy((Str *)this, &o); }
};
inline bool operator<(const Str &a, const KStr &b) { return string_compare(&a, (const Str *)&b) < 0; }

struct Value;
extern "C" void pair_destruct_NamedData(Value *v) throw();
struct Value {
    const KStr first;
    void *second;
    Value(const Str &a, void *const &b) : first(a), second(b) {}
    ~Value() { pair_destruct_NamedData(this); }
};

struct Node {
    int color;
    Node *parent;
    Node *left;
    Node *right;
    Value value;
};

struct OutOfLine {};
struct Iter;
extern "C" void tree_copyIterator_NamedData(Iter *self, const Iter *o) throw();

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(const Iter &o, OutOfLine) { tree_copyIterator_NamedData(this, &o); }
    Value &operator*() const { return node->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less { bool operator()(const Str &a, const KStr &b) const { return a < b; } };

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" {
Iter tree_lowerBound_NamedData(Tree *t, const Str &k) throw();
Iter tree_insertNear_NamedData(Tree *t, Iter pos, const Value &v) throw();
}

struct Map {
    Tree t;
    Iter lower_bound(const Str &k) { return tree_lowerBound_NamedData(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return tree_insertNear_NamedData(&t, Iter(pos, OutOfLine()), v); }
    void *&operator[](const Str &k)
    {
        Iter i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, Value(k, (void *)0));
        return (*i).second;
    }
};

struct Owner {
    u8 pad[0x40];
    Map names;
};

extern "C" {
s32 exdb_getRowCount(void) throw();
const char *exdb_getRow(s32 i) throw();
}

extern "C" void ExdbReader_indexRows(Owner *self)
{
    s32 i;

    for (i = 0; i < exdb_getRowCount(); i++) {
        const char *name = exdb_getRow(i);
        Str key(name);
        self->names[key] = (void *)name;
    }
}
