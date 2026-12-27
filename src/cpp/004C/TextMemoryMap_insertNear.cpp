// std::_Rb_tree<unsigned int, ...>::insert_unique(iterator hint, const value_type &v) (GCC 3.2 _Rb_tree),
// placeholder names. _ZNSt22_Rb_tree_base_iterator12_M_decrementEv = _Rb_tree_base_iterator::_M_decrement, LetterOffsetMap_insert = insert_unique(const
// value_type &), LetterOffsetMap_insertNode = _M_insert(x, y, v). The flag assignment inside the condition keeps the && result in
// a QImode temp (retail andi 0xff test).
typedef unsigned int Key;

struct Less { bool operator()(const Key &a, const Key &b) const { return a < b; } };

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

struct Pair {
    Iter first;
    bool second;
};

extern "C" void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(Iter *it);

struct Tree {
    Node *header;
    unsigned int count;
    Less comp;
};
extern "C" Pair LetterOffsetMap_insert(Tree *t, const Key &v);
extern "C" Iter LetterOffsetMap_insertNode(Tree *t, Node *x, Node *y, const Key &v);
extern "C" Pair TextMemoryMap_insert(Tree *t, const Key &v);
extern "C" Iter TextMemoryMap_insertNode(Tree *t, Node *x, Node *y, const Key &v);


extern "C" Iter TextMemoryMap_insertNear(Tree *t, Iter pos, const Key &v)
{
    if (pos.node == t->header->left) {
        if (t->count > 0 && t->comp(v, pos.node->value))
            return TextMemoryMap_insertNode(t, pos.node, pos.node, v);
        else
            return TextMemoryMap_insert(t, v).first;
    } else if (pos.node == t->header) {
        if (t->comp(t->header->right->value, v))
            return TextMemoryMap_insertNode(t, 0, t->header->right, v);
        else
            return TextMemoryMap_insert(t, v).first;
    } else {
        Iter before = pos;
        _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&before);
        bool ok; if ((ok = (t->comp(before.node->value, v) && t->comp(v, pos.node->value)))) {
            if (before.node->right == 0)
                return TextMemoryMap_insertNode(t, 0, before.node, v);
            else
                return TextMemoryMap_insertNode(t, pos.node, pos.node, v);
        } else
            return TextMemoryMap_insert(t, v).first;
    }
}
