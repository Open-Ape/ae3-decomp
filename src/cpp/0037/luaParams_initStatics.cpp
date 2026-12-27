#include "common.h"

/* Header and string layouts inferred from the tree links and 12-byte reference block. */
struct Node {
    s32 color;
    Node *parent;
    Node *left;
    Node *right;
};

struct Tree {
    Node *header;
    s32 count;
};

struct Rep { s32 len, cap, refs; };
/* matching device: align each empty allocator slot on a quadword boundary. */
struct Alloc { u8 pad; Alloc() {} } __attribute__((aligned(16)));
struct String { char *p; };
extern "C" {
extern Tree D_00745158;
extern String D_00745168;
extern Rep D_00772900;
void *malloc_alloc_allocate(u32);
void tree_clear_LuaParam(Tree *);
void tree_freeHeader_LuaParam(Tree *);
void string_Rep_M_dispose(Rep *, Alloc *);
void allocator_destruct_Char(Alloc *);
void allocator_destruct_base_Char(String *);

/* Creates the empty map and the empty namespace of lua_param at program start, and frees them at the end. */
void luaParams_initStatics(s32 init, s32 priority)
{
    /* matching device: retain the first allocator slot before the cleanup temporary. */
    Alloc spare;
    s32 mismatch = priority ^ 65535;
    s32 skip = mismatch | (init ^ 1);
    if (!skip) {
        Tree *t = &D_00745158;
        t->header = 0;
        t->header = (Node *)malloc_alloc_allocate(24);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
        /* matching device: keep the second initialization test after linking the header. */
        asm("" : "+r"(skip));
    }
    if (!skip) {
        Alloc alloc;
        Rep *base = &D_00772900;
        ++base->refs;
        D_00745168.p = (char *)(base + 1);
        allocator_destruct_Char(&alloc);
    }
    if (!(mismatch | init)) {
        Alloc cleanup;
        string_Rep_M_dispose((Rep *)D_00745168.p - 1, &cleanup);
        allocator_destruct_Char(&cleanup);
        allocator_destruct_base_Char(&D_00745168);
        tree_clear_LuaParam(&D_00745158);
        tree_freeHeader_LuaParam(&D_00745158);
    }
}
}
