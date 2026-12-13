// Reconstructed container operation with placeholder class and field names.
struct Key { int a; int b; char pad[24]; };
extern "C" {
int func_00627E60(const Key *a, const Key *b);
void *malloc(unsigned int n);
void *func_0044E280(unsigned int n);
void func_00524194(void *p, const Key &v);
void func_0049C26C(void *z, void *&root);
}
inline bool operator<(const Key &a, const Key &b) { return func_00627E60(&a, &b) < 0; }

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
extern "C" Node *func_005244A4(Tree *t, const Key &v);

struct Tree {
    Node *header;
    unsigned int count;
    Node *create_node(const Key &v) { return func_005244A4(this, v); }
    Node *create_node_inl(const Key &v) {
        void *r = malloc(sizeof(Node));
        if (0 == r) r = func_0044E280(sizeof(Node));
        Node *tmp = (Node *)r;
        void *p = &tmp->value;
        if (p) func_00524194(p, v);
        return tmp;
    }
};
void func_00524194(void *p, const Key &v);
extern "C" Node *func_005244A4(Tree *t, const Key &v);


extern "C" Iter func_00523A38(Tree *t, Node *x, Node *y, const Key &v)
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
    func_0049C26C(z, (void *&)t->header->parent);
    ++t->count;
    return Iter(z);
}
