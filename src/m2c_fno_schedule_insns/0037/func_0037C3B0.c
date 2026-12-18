/* matching device: -fno-schedule-insns keeps the traversal and cleanup loads in order. */
#include "common.h"

/* Node links follow the tree iterator in func_0049C150. The item layout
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
void func_0037C090(void);
void *func_00627248(void *, const char *, u32);
void func_00626D48(void *, void *);
void func_00626C70(void *);
void func_0049C148(void *);
void _ZdlPv(void *);
void func_0049C150(State *);
void func_005E66A8(s32, void *);

void func_0037C3B0(void)
{
    State it;

    func_0037C090();
    func_00627248(&D_00745168, D_007193E0, strlen(D_007193E0));
    it.current = D_00745158.head->left;
    it.end = D_00745158.head;
    while (it.current != it.end) {
        Item *item = it.current->item;
        /* matching device: form the field address in the null check delay slot. */
        void *field = (void *)((u32)item + 12);
        if (item) {
            func_00626D48(item->data - 12, it.allocator);
            func_00626C70(it.allocator);
            func_0049C148(field);
            _ZdlPv(item);
        }
        func_0049C150(&it);
        it.end = D_00745158.head;
    }

    if (D_00745158.count) {
        func_005E66A8((s32)&D_00745158, D_00745158.head->parent);
        D_00745158.count = 0;
        D_00745158.head->left = D_00745158.head;
        D_00745158.head->parent = 0;
        D_00745158.head->right = D_00745158.head;
    }
}
