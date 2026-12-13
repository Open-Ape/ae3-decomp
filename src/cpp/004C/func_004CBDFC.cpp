// Reconstructed container operation with placeholder class and field names.
typedef unsigned short Key;

struct Value {
    const Key first;
    int second;
    Value(const Key &k, const int &v) : first(k), second(v) {}
};

struct Node {
    int color;
    Node *parent;
    Node *left;
    Node *right;
    Value value;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Value &operator*() const { return node->value; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct Less { bool operator()(const Key &a, const Key &b) const { return a < b; } };

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" Iter func_004C9E10(Tree *t, const Key &k) throw();
extern "C" Iter func_004C9E54(Tree *t, Iter pos, const Value &v) throw();

struct Map {
    Tree t;
    Iter lower_bound(const Key &k) { return func_004C9E10(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return func_004C9E54(&t, pos, v); }
};
extern "C" Iter func_004C9E10(Tree *t, const Key &k) throw();
extern "C" Iter func_004C9E54(Tree *t, Iter pos, const Value &v) throw();


extern "C" int &func_004CBDFC(Map *m, const Key &k)
{
    Iter i = m->lower_bound(k);
    if (i == m->end() || m->key_comp()(k, (*i).first))
        i = m->insert(i, Value(k, int()));
    return (*i).second;
}
