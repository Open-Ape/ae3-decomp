#include "common.h"

/* The two adjacent trees and the 16-bit key follow the layouts inferred from the map accesses. */
typedef u16 Key;

extern "C" Key func_001ED458(Key k);

struct Value {
    const Key first;
    int second;
    Value(const Key &a, const int &b) : first(a), second(b) {}
};

struct Node;
struct NodeBase {
    int color;
    Node *parent;
    Node *left;
    Node *right;
};

struct Node : NodeBase {
    Value value;
};

struct OutOfLine {};
struct Iter;
extern "C" {
void func_004CEBCC(Iter *self, Node *n) throw();
void func_004CEC84(Iter *self, const Iter *o) throw();
}

struct Iter {
    NodeBase *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(Node *n, OutOfLine) { func_004CEBCC(this, n); }
    Iter(const Iter &o, OutOfLine) { func_004CEC84(this, &o); }
    Value &operator*() const { return static_cast<Node *>(node)->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less { bool operator()(const Key &a, const Key &b) const { return a < b; } };

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" {
Iter func_004CE618(Tree *t, const Key &k) throw();
Iter func_004CE68C(Tree *t, const Key &k) throw();
Iter func_004CE6D0(Tree *t, Iter pos, const Value &v) throw();
}

struct Map {
    Tree t;
    Iter find(const Key &k) { return func_004CE618(&t, k); }
    Iter lower_bound(const Key &k) { return func_004CE68C(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return func_004CE6D0(&t, Iter(pos, OutOfLine()), v); }
    int &operator[](const Key &k) {
        Iter i = lower_bound(k);
        if (i == Iter(t.header, OutOfLine()) || key_comp()(k, (*i).first))
            i = insert(i, Value(k, int()));
        return (*i).second;
    }
};

struct Holder { Map m1, m2; };
extern Holder *D_0063F974;
extern "C" void func_0049C150(Iter *) throw();

extern "C" int func_001ED4A0(Key key)
{
    key = func_001ED458(key);
    if (!(D_0063F974->m2.find(key) == D_0063F974->m2.end()))
        return D_0063F974->m2[key];
    Node *h = D_0063F974->m2.t.header;
    /* A missing key walks the second tree to its end before returning zero. */
    for (Iter i(h->left); !(i == D_0063F974->m2.end()); )
        func_0049C150(&i);
    return 0;
}
