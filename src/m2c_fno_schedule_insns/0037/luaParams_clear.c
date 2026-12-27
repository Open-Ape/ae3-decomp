/* matching device: -fno-schedule-insns keeps the traversal and cleanup loads in order. */
#include "common.h"

/* Node links follow the tree iterator in tree_incrementIterator. The item layout
 * is inferred from the string data at offset 12. */
typedef struct { u8 pad[12]; u8 *data; } Item;
typedef struct Node Node;
struct Node {
    s32 color;
    Node *parent, *left, *right;
    u32 key;
    Item *item;
};
typedef struct { Node *head; u32 count; } Tree;
typedef struct {
    Node *current;
    u8 pad[12];
    Node *end;
    u8 gap[12];
    u8 allocator[16];
} State;

extern char D_007193E0[];
extern Tree D_00745158;
extern void *D_00745168;
u32 strlen(const char *);
void luaParams_walkAll(void);
void *string_assignCharsN(void *, const char *, u32);
void string_Rep_M_dispose(void *, void *);
void allocator_destruct_Char(void *);
void string_Alloc_hider_destruct(void *);
void _ZdlPv(void *);
void tree_incrementIterator(State *);
void tree_erase_LuaParam(s32, void *);

/* Forgets all values that level scripts have set with lua_param and the namespace. */
void luaParams_clear(void)
{
    State it;

    luaParams_walkAll();
    string_assignCharsN(&D_00745168, D_007193E0, strlen(D_007193E0));
    it.current = D_00745158.head->left;
    it.end = D_00745158.head;
    while (it.current != it.end) {
        Item *item = it.current->item;
        /* matching device: form the field address in the null check delay slot. */
        void *field = (void *)((u32)item + 12);
        if (item) {
            string_Rep_M_dispose(item->data - 12, it.allocator);
            allocator_destruct_Char(it.allocator);
            string_Alloc_hider_destruct(field);
            _ZdlPv(item);
        }
        tree_incrementIterator(&it);
        it.end = D_00745158.head;
    }

    if (D_00745158.count) {
        tree_erase_LuaParam((s32)&D_00745158, D_00745158.head->parent);
        D_00745158.count = 0;
        D_00745158.head->left = D_00745158.head;
        D_00745158.head->parent = 0;
        D_00745158.head->right = D_00745158.head;
    }
}
