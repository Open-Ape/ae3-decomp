#include "text_panel.h"
typedef unsigned short Key;


struct Value {
    const Key first;
    float second;
    Value(const Key &a, const float &b) : first(a), second(b) {}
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
void func_004CEC90(Iter *self, Node *n) throw();
void func_004CBEAC(Iter *self, const Iter *o) throw();
}

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Iter(Node *n, OutOfLine) { func_004CEC90(this, n); }
    Iter(const Iter &o, OutOfLine) { func_004CBEAC(this, &o); }
    Value &operator*() const { return node->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less { bool operator()(const Key &a, const Key &b) const { return a < b; } };

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" {
Iter func_004C9FAC(Tree *t, const Key &k) throw();
Iter func_004C9E10(Tree *t, const Key &k) throw();
Iter func_004C9E54(Tree *t, Iter pos, const Value &v) throw();
}

struct Map {
    Tree t;
    Iter find(const Key &k) { return func_004C9FAC(&t, k); }
    Iter lower_bound(const Key &k) { return func_004C9E10(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return func_004C9E54(&t, Iter(pos, OutOfLine()), v); }
    float &operator[](const Key &k) {
        Iter i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, Value(k, float()));
        return (*i).second;
    }
};

/* Sets the width of one letter, as a part of the full width. The Japanese version has no such widths. */
#ifndef VERSION_SCPS_15096
extern "C" void func_001E5FCC(TextLabel *self, int letter, float width)
{
    Key k = letter;
    (*(Map *)&self->panel->widths)[k] = width;
}
#endif
