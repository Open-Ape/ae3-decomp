// std::map<std::string, T>::operator[](const key_type &) (GCC 3.2 libstdc++ shape), placeholder names.
// func_0053C5EC = lower_bound, func_00627E60 = std::string::compare, func_00626FB0 = std::string copy ctor,
// func_0053C66C = _Rb_tree::insert_unique(iterator, const value_type &).
struct Key { char *data; Key(const Key &o); int compare(const Key &o) const; };
extern "C" int func_00627E60(const Key *a, const Key *b) throw();
extern "C" void func_00626FB0(Key *a, const Key *b) throw();
inline int Key::compare(const Key &o) const { return func_00627E60(this, &o); }
inline bool operator<(const Key &a, const Key &b) { return a.compare(b) < 0; }
inline Key::Key(const Key &o) { func_00626FB0(this, &o); }

struct Value {
    Key first;
    int second;
    Value(const Key &k, const int &v) : first(k), second(v) {}
    ~Value();
};
struct Rep { int len, cap, ref; };
struct Alloc {
    Alloc() throw() {}
    Alloc(const Alloc &) throw() {}
    ~Alloc() throw() {}
};
extern "C" void func_00626D48(Rep *, const Alloc *) throw();
extern "C" void func_00626C70(Alloc *) throw();
extern "C" void func_0049C148(void *) throw();
inline Value::~Value()
{
    const Alloc &a = Alloc();
    func_00626D48((Rep *)first.data - 1, &a);
    func_00626C70(const_cast<Alloc *>(&a));
    func_0049C148(&first);
}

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
extern "C" void **func_0053C5EC(void **out, void **tree, void *key) throw();
extern "C" Iter func_0053C66C(Tree *t, Iter pos, const Value &v) throw();

struct Map {
    Tree t;
    void lower_bound(Iter &i, const Key &k)
    {
        func_0053C5EC((void **)&i.node, (void **)&t.header, const_cast<Key *>(&k));
    }
    Iter end() { return Iter(t.header); }
    Less key_comp() const { return t.comp; }
    Iter insert(Iter pos, const Value &v) { return func_0053C66C(&t, pos, v); }
};

extern "C" int &func_0053C444(Map *m, const Key &k)
{
    Iter i;
    m->lower_bound(i, k);
    if (i == m->end() || m->key_comp()(k, (*i).first))
        i = m->insert(i, Value(k, int()));
    return (*i).second;
}
