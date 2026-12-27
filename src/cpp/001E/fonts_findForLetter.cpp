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

/* Finds the loaded font that has a letter, by the character set to which its code belongs; 0 if there is none. */
Item *fonts_findForLetter(const String &)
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
u32 characterSets_find(s32);
s32 characterSet_fromName(s128);
void tree_incrementIterator(Iterator *);

/* Finds the loaded font that has a letter, by the character set to which its code belongs; 0 if there is none. */
Item *fonts_findForLetter(u16 c)
{
    s32 key = characterSets_find(c);
    Node *header = D_0063F96C->hdr;
    Iterator it(header->left);
    Iterator end(header);
    while (it != end) {
        if (characterSet_fromName(it.n->entry->data->value) == key) {
            return it.n->entry;
        }
        tree_incrementIterator(&it);
        end.n = D_0063F96C->hdr;
    }
    return 0;
}
}
#endif
