// std::map<std::string, T>::operator[](const key_type &) (GCC 3.2 libstdc++ shape), placeholder names.
// tree_lowerBound_SoundResourceSlot = lower_bound, string_compare = std::string::compare, string_constructCopy = std::string copy ctor,
// tree_insertNear_SoundResourceSlot = _Rb_tree::insert_unique(iterator, const value_type &), pair_destruct_SoundResourceSlot = ~pair.
struct Key { int dummy; Key(const Key &o); int compare(const Key &o) const; };
extern "C" int string_compare(const Key *a, const Key *b) throw();
extern "C" void string_constructCopy(Key *a, const Key *b) throw();
inline int Key::compare(const Key &o) const { return string_compare(this, &o); }
inline bool operator<(const Key &a, const Key &b) { return a.compare(b) < 0; }
inline Key::Key(const Key &o) { string_constructCopy(this, &o); }

struct Value {
    Key first;
    int second;
    Value(const Key &k, const int &v) : first(k), second(v) {}
    ~Value();
};
extern "C" void pair_destruct_SoundResourceSlot(Value *v) throw();
inline Value::~Value() { pair_destruct_SoundResourceSlot(this); }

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
extern "C" Iter tree_lowerBound_SoundResourceSlot(Tree *t, const Key &k) throw();
extern "C" Iter tree_insertNear_SoundResourceSlot(Tree *t, Iter pos, const Value &v) throw();

struct Map {
    Tree t;
    Iter lower_bound(const Key &k) { return tree_lowerBound_SoundResourceSlot(&t, k); }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return tree_insertNear_SoundResourceSlot(&t, pos, v); }
};

extern "C" int &map_get_SoundResourceSlot(Map *m, const Key &k)
{
    Iter i = m->lower_bound(k);
    if (i == m->end() || m->key_comp()(k, (*i).first))
        i = m->insert(i, Value(k, int()));
    return (*i).second;
}
