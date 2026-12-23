/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "text_panel.h"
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
/* Looks up the width that func_001E5FCC has set for a letter. The Japanese version has no such widths. */
#ifndef VERSION_SCPS_15096
extern "C" bool func_001E6094(TextLabel *self, int letter, float *width)
{
    Key key = letter;
    if (((Map *)&self->panel->widths)->size() == 0)
        return false;
    if (((Map *)&self->panel->widths)->find(key) == ((Map *)&self->panel->widths)->end())
        return false;
    *width = (*(Map *)&self->panel->widths)[key];
    return true;
}
#endif
