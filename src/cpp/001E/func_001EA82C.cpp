// Copies four totals of the object at D_0063F968 (+0x20..+0x2C) to the outputs and, when its std::map<u32, Quad>
// (+0x30) holds key, adds that entry's four values (read through map::operator[]) to them. GCC 3.2 libstdc++
// shape, placeholder names: func_004CCAA8 = _Rb_tree::find, func_004CCB14 = _Rb_tree::lower_bound,
// func_004CCB58 = _Rb_tree::insert_unique(iterator, const value_type &); inside operator[] the iterator's
// constructors are out of line: func_004CD1D4 = iterator(_Link_type) (end()), func_004CD1DC = iterator copy.
// The end() iterator constructor takes the header by const reference: a by-value Node* parameter adds one register
// copy inside the live range of &key, which (with the REG_EQUIV live-length doubling in local-alloc) makes the outputs'
// b pointer win s2 over &key; retail keeps &key in s2 and b in s3.
#include "common.h"
typedef unsigned int Key;

struct Quad {
    s32 a, b, c, d;
    Quad() { d = 0; c = 0; b = 0; a = 0; }
};

struct Value {
    const Key first;
    Quad second;
    Value(const Key &k, const Quad &q) : first(k), second(q) {}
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
extern "C" {
void func_004CD1D4(Iter *self, Node *n) throw();
void func_004CD1DC(Iter *self, const Iter *o) throw();
}

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(Node *const &n, OutOfLine) { func_004CD1D4(this, n); }
    Iter(const Iter &o, OutOfLine) { func_004CD1DC(this, &o); }
    Value &operator*() const { return node->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct Less { bool operator()(const Key &a, const Key &b) const { return a < b; } };

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" {
Iter func_004CCAA8(Tree *t, const Key &k) throw();
Iter func_004CCB14(Tree *t, const Key &k) throw();
Iter func_004CCB58(Tree *t, Iter pos, const Value &v) throw();
}

struct Map {
    Tree t;
    Iter find(const Key &k) { return func_004CCAA8(&t, k); }
    Iter lower_bound(const Key &k) { return func_004CCB14(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return func_004CCB58(&t, Iter(pos, OutOfLine()), v); }
    Quad get(const Key &k) {
        Iter i = lower_bound(k);
        if (i == Iter(t.header, OutOfLine()) || key_comp()(k, (*i).first))
            i = insert(i, Value(k, Quad()));
        return i.node->value.second;
    }
};

struct Global {
#ifdef VERSION_SCPS_15096
    u8 pad[0x10];
#else
    u8 pad[0x20];
#endif
    s32 total[4];
    Map map;
};

extern "C" Global *D_0063F968;
#ifdef VERSION_SCPS_15096
extern "C" Quad *func_004CBDFC(Map *, const Key &) throw();
#endif

extern "C" void func_001EA82C(Key key, s32 *a, s32 *b, s32 *c, s32 *d)
{
    *a = D_0063F968->total[0];
    *b = D_0063F968->total[1];
    *c = D_0063F968->total[2];
    *d = D_0063F968->total[3];
    if (D_0063F968->map.find(key) != D_0063F968->map.end()) {
#ifdef VERSION_SCPS_15096
        Quad q = *func_004CBDFC(&D_0063F968->map, key);
#else
        Quad q = D_0063F968->map.get(key);
#endif
        *a += q.a;
        *b += q.b;
        *c += q.c;
        *d += q.d;
    }
}
