#include "common.h"
struct NodeBase {
    int color;
    NodeBase *parent;
    NodeBase *left;
    NodeBase *right;
};
struct Node : NodeBase {
    int first;
    void *second;
};
extern "C" void tree_incrementIterator(void *it);
extern "C" s32 Font_beforeFrame(void *p);

struct IterBase {
    NodeBase *_M_node;
    void _M_increment() { tree_incrementIterator(this); }
};
struct Iter : IterBase {
    Iter() {}
    Iter(Node *n) { _M_node = n; }
    Iter(const Iter &o) { _M_node = o._M_node; }
    Iter &operator++() { _M_increment(); return *this; }
    Node *operator->() const { return (Node *)_M_node; }
};
inline bool operator!=(const IterBase &a, const IterBase &b) { return a._M_node != b._M_node; }
struct Tree {
    int pad;
    Node *header;
    Iter begin() { return (Node *)header->left; }
    Iter end() { return header; }
};
extern "C" Tree *D_0063F96C;
extern "C" s32 Font_afterFrame(void *p);


#ifdef VERSION_SCPS_15096
// The Japanese version keeps one text object instead of a map of them.
struct Single {
    char pad00[0x14];
    void *text;
};

/* Draws the letters of all loaded fonts that were collected in this frame. */
extern "C" s32 fonts_afterFrame(void)
{
    return Font_afterFrame(((Single *)D_0063F96C)->text);
}
#else
/* Draws the letters of all loaded fonts that were collected in this frame. */
extern "C" void fonts_afterFrame(void)
{
    for (Iter it = D_0063F96C->begin(); it != D_0063F96C->end(); ++it) {
        Font_afterFrame(it->second);
    }
}
#endif
