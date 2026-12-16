/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"
typedef unsigned short Key;

struct Node;

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less {};

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
    bool empty() const { return count == 0; }
};

extern "C" Iter func_004C9FAC(Tree *, const Key &) throw();
extern "C" int &func_004CBDFC(Tree *, const Key &) throw();

struct Map {
    Tree t;
    Iter find(const Key &k) { return func_004C9FAC(&t, k); }
    Iter end() { return Iter(t.header); }
    unsigned int size() const { return t.count; }
    float &operator[](const Key &k) { return reinterpret_cast<float &>(func_004CBDFC(&t, k)); }
};
struct Inner {
    u8 pad[0x294];
    Map m;
};
struct Obj {
    u8 pad[0x18];
    Inner *in;
};

extern "C" bool func_001E6094(Obj *self, int id, float *out)
{
    Key key = id;
    if (self->in->m.size() == 0)
        return false;
    if (self->in->m.find(key) == self->in->m.end())
        return false;
    *out = self->in->m[key];
    return true;
}
