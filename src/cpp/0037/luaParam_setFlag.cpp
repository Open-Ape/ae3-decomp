#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
s32 string_concat(s32, s32, s32) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

struct String {
    char *p;
} __attribute__((aligned(16)));

struct Entry {
    s32 type;
    f32 value;
    u8 flag;
    char *name;
};

extern "C" Rep D_00772900;

struct Node;
struct iterator {
    Node *node;
    iterator() {}
    iterator(Node *n) { node = n; }
    iterator(const iterator &o) { node = o.node; }
};

struct Map;
extern "C" iterator tree_find_LuaParam(Map *m, const String &k) throw();
extern "C" int &map_get_LuaParam(Map *m, const String &k) throw();
struct Map {
    Node *header;
    u32 count;
    iterator find(const String &k) { return tree_find_LuaParam(this, k); }
    iterator end() { return iterator(header); }
    int &operator[](const String &k) { return map_get_LuaParam(this, k); }
};

extern "C" Map D_00745158;
extern "C" String D_00745168;

/* Stores a yes or no that a level script sets with lua_param under namespace and key; the first value stays. */
extern "C" void luaParam_setFlag(const char *key, u8 flag)
{
    String k, text;
    Alloc init, alloc;

    string_constructWithCString(&text, key, &init);
    string_concat((s32)&k, (s32)&D_00745168, (s32)&text);
    string_Rep_M_dispose((Rep *)text.p - 1, &alloc);
    allocator_destruct_Char(&alloc);
    allocator_destruct_base_Char(&text);

    iterator found = D_00745158.find(k);
    iterator end = D_00745158.end();
    if (found.node == end.node) {
        int &slot = D_00745158[k];
        Entry *entry = new Entry;
        entry->flag = flag;
        entry->type = 3;
        Rep *base = &D_00772900;
        s32 refs = base->ref;
        char *empty = (char *)(base + 1);
        __asm__ volatile("" : : "r"(refs)); /* matching device: load the count before publishing the string. */
        entry->name = empty;
        Alloc *allocator = &alloc;
        __asm__ volatile("" : : "r"(allocator)); /* matching device: prepare the allocator before updating the count. */
        base->ref = refs + 1;
        allocator_destruct_Char(allocator);
        slot = (int)entry;
    }
    string_Rep_M_dispose((Rep *)k.p - 1, &alloc);
    allocator_destruct_Char(&alloc);
    allocator_destruct_base_Char(&k);
}
