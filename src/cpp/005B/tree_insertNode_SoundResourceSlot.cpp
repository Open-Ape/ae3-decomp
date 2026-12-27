// std::_Rb_tree<K,V,...>::_M_insert(x, y, v) (GCC 3.2 libstdc++ shape), placeholder names.
struct Key { int a; int b; };
extern "C" {
int string_compare(const Key *a, const Key *b);
void *malloc(unsigned int n);
void *malloc_alloc_oom_malloc(unsigned int n);
void pair_copy_SoundResourceSlot(void *p, const Key &v);
void tree_rebalance(void *z, void *&root);
}
inline bool operator<(const Key &a, const Key &b) { return string_compare(&a, &b) < 0; }

struct Node {
    int color;
    Node *parent;
    Node *left;
    Node *right;
    Key value;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};

struct Tree;
extern "C" Node *tree_createNode_SoundResourceSlot(Tree *t, const Key &v);

struct Tree {
    Node *header;
    unsigned int count;
    Node *create_node(const Key &v) { return tree_createNode_SoundResourceSlot(this, v); }
    Node *create_node_inl(const Key &v) {
        void *r = malloc(sizeof(Node));
        if (0 == r) r = malloc_alloc_oom_malloc(sizeof(Node));
        Node *tmp = (Node *)r;
        void *p = &tmp->value;
        if (p) pair_copy_SoundResourceSlot(p, v);
        return tmp;
    }
};

extern "C" Iter tree_insertNode_SoundResourceSlot(Tree *t, Node *x, Node *y, const Key &v)
{
    Node *z;
    if (y == t->header || x != 0 || v < y->value) {
        z = t->create_node_inl(v);
        y->left = z;
        if (y == t->header) {
            t->header->parent = z;
            t->header->right = z;
        } else if (y == t->header->left)
            t->header->left = z;
    } else {
        z = t->create_node(v);
        y->right = z;
        if (y == t->header->right)
            t->header->right = z;
    }
    z->parent = y;
    z->left = 0;
    z->right = 0;
    tree_rebalance(z, (void *&)t->header->parent);
    ++t->count;
    return Iter(z);
}
