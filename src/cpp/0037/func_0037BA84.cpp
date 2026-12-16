#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
s32 func_0049BF08(s32, s32, s32) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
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
extern "C" iterator func_005E6408(Map *m, const String &k) throw();
extern "C" int &func_005E69A8(Map *m, const String &k) throw();
struct Map {
    Node *header;
    u32 count;
    iterator find(const String &k) { return func_005E6408(this, k); }
    iterator end() { return iterator(header); }
    int &operator[](const String &k) { return func_005E69A8(this, k); }
};

extern "C" Map D_00745158;
extern "C" String D_00745168;

extern "C" void func_0037BA84(const char *key, u8 flag)
{
    String k, text;
    Alloc init, alloc;

    func_00627128(&text, key, &init);
    func_0049BF08((s32)&k, (s32)&D_00745168, (s32)&text);
    func_00626D48((Rep *)text.p - 1, &alloc);
    func_00626C70(&alloc);
    func_00626C68(&text);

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
        func_00626C70(allocator);
        slot = (int)entry;
    }
    func_00626D48((Rep *)k.p - 1, &alloc);
    func_00626C70(&alloc);
    func_00626C68(&k);
}
