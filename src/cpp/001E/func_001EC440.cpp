#include "common.h"

#ifdef VERSION_SCPS_15096
/* The Japanese version has only one font at a time, which the font manager holds directly instead of in a tree. The name of
 * the font is passed, but not used. */
struct Item;
struct String;
struct FontManager {
    u8 pad[0x14];
    Item *font;
};

extern "C" {
extern FontManager *D_0063F96C;

Item *func_001EC440(const String &)
{
    return D_0063F96C->font;
}
}
#else
/* The node links and data fields are inferred from the tree traversal. */
struct Data { u8 pad[0x20]; s128 value; };
struct Item { u8 pad[0x28]; Data *data; };
struct Node { u8 pad[8]; Node *left; u8 pad2[8]; Item *entry; };
struct Iterator {
    Node *n;
    Iterator(Node *x) : n(x) {}
    Iterator(const Iterator &o) : n(o.n) {}
    bool operator!=(const Iterator &o) const { return n != o.n; }
};
struct Tree {
    u8 pad[4];
    Node *hdr;
};

extern "C" {
extern Tree *D_0063F96C;
u32 func_001DFA10(s32);
s32 func_001DFA98(s128);
void func_0049C150(Iterator *);

Item *func_001EC440(u16 c)
{
    s32 key = func_001DFA10(c);
    Node *header = D_0063F96C->hdr;
    Iterator it(header->left);
    Iterator end(header);
    while (it != end) {
        if (func_001DFA98(it.n->entry->data->value) == key) {
            return it.n->entry;
        }
        func_0049C150(&it);
        end.n = D_0063F96C->hdr;
    }
    return 0;
}
}
#endif
