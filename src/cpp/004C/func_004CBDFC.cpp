// Reconstructed container operation with placeholder class and field names.
#ifdef VERSION_SCPS_15096
/* An older form of the container: a wider key and four words per entry. */
typedef unsigned int Key;
struct Data {
    int words0, words1, words2, words3;
    Data() { words0 = words1 = words2 = words3 = 0; }
};
#else
typedef unsigned short Key;
typedef int Data;
#endif

struct Value {
    const Key first;
    Data second;
    Value(const Key &k, const Data &v) : first(k), second(v) {}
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

#ifdef VERSION_SCPS_15096
extern "C" Iter func_004CCB14(Tree *t, const Key &k) throw();
extern "C" Iter func_004CCB58(Tree *t, Iter pos, const Value &v) throw();
#endif

struct Map {
    Tree t;
#ifdef VERSION_SCPS_15096
    Iter lower_bound(const Key &k) { return func_004CCB14(&t, k); }
#else
    Iter lower_bound(const Key &k) { return func_004C9E10(&t, k); }
#endif
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
#ifdef VERSION_SCPS_15096
    Iter insert(Iter pos, const Value &v) { return func_004CCB58(&t, pos, v); }
#else
    Iter insert(Iter pos, const Value &v) { return func_004C9E54(&t, pos, v); }
#endif
};
extern "C" Iter func_004C9E10(Tree *t, const Key &k) throw();
extern "C" Iter func_004C9E54(Tree *t, Iter pos, const Value &v) throw();


extern "C" Data &func_004CBDFC(Map *m, const Key &k)
{
    Iter i = m->lower_bound(k);
    if (i == m->end() || m->key_comp()(k, (*i).first))
        i = m->insert(i, Value(k, Data()));
    return (*i).second;
}
