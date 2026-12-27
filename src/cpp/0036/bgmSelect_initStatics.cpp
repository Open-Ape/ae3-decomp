/* Static initialisation and destruction of this unit's globals (the compiler's (initialize, priority) entry): three
   empty maps and five empty strings, destroyed in reverse order. Names are inferred. */
#include "common.h"

struct Tree;
struct String;
struct Rep;
struct Node { s32 color; Node *parent, *left, *right; s32 value[2]; };

/* The library's empty allocator objects; the temporaries only take up stack space. */
struct TreeAlloc {
    TreeAlloc() throw() {}
    ~TreeAlloc() throw() {}
} __attribute__((aligned(16)));
struct CharAlloc;

extern "C" {
Node *malloc_alloc_allocate(u32 size) throw();
void tree_allocateHeader_SoundResourceSlot(Tree *t, const TreeAlloc *a) throw();
void tree_freeHeader_SoundResourceSlot(Tree *t) throw();
void tree_makeEmpty_SoundResourceSlot(Tree *t) throw();
void tree_clear_SoundResourceSlot(Tree *t) throw();
void allocator_destruct_base_Char(String *s) throw();
void allocator_destruct_Char(CharAlloc *a) throw();
void string_Rep_M_dispose(Rep *r, const CharAlloc *a) throw();
extern Rep D_00772900;
}

struct CharAlloc {
    CharAlloc() throw() {}
    ~CharAlloc() throw() { allocator_destruct_Char(this); }
} __attribute__((aligned(16)));

struct Rep {
    u32 len, cap;
    s32 ref;
    char *refcopy() { ++ref; return (char *)(this + 1); }
};

struct String {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    void construct(const CharAlloc & = CharAlloc()) { p = D_00772900.refcopy(); }
    void destroy()
    {
        {
            CharAlloc a;
            string_Rep_M_dispose(rep(), &a);
        }
        allocator_destruct_base_Char(this);
    }
};

/* allocate(n) of the library's node allocator. Its zero test is folded away for n = 1, but it still ends the first
   block early, which is why retail tests the (initialize, priority) pair again after the first map. */
static inline Node *allocate(u32 n)
{
    return n != 0 ? malloc_alloc_allocate(n * sizeof(Node)) : 0;
}

struct Tree {
    Node *header;
    s32 count;
    void destroy()
    {
        tree_clear_SoundResourceSlot(this);
        tree_freeHeader_SoundResourceSlot(this);
    }
};

/* The first map has its constructor inlined, the other two call the shared base constructor. */
struct InlineTree : Tree {
    void construct(const TreeAlloc & = TreeAlloc())
    {
        header = 0;
        header = allocate(1);
        count = 0;
        header->color = 0;
        header->parent = 0;
        header->left = header;
        header->right = header;
    }
};
struct SharedTree : Tree {
    void construct(const TreeAlloc &a = TreeAlloc())
    {
        tree_allocateHeader_SoundResourceSlot(this, &a);
        count = 0;
        tree_makeEmpty_SoundResourceSlot(this);
    }
};

extern "C" {
extern InlineTree D_00744D18;
extern SharedTree D_00744D28, D_00744D38;
extern String D_00744D48, D_00744D50, D_00744D58, D_00744D60, D_00744D68;
}

extern "C" void bgmSelect_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D18.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D28.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D38.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D48.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D50.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D58.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D60.construct();
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) D_00744D68.construct();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D68.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D60.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D58.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D50.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D48.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D38.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D28.destroy();
    if (((priority ^ 0xFFFF) | init) == 0) D_00744D18.destroy();
}
