#include "common.h"

/* Each map value is a pointer to a named entry. */
struct Entry;
struct Iterator { void *node; };
struct Tree { void *head; };
struct Table { u8 pad[16]; Tree tree; };
struct Owner { u8 pad[20]; Table *table; };
struct String { char *text; };
struct Alloc { char pad; };

extern "C" {
void func_00627128(String *, const char *, Alloc *);
void func_004CA3A8(Iterator *, Tree *, const String *);
Entry *&func_004CC0C8(Tree *, const String &);
void func_00626D48(void *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
}

static inline void releaseKey(String *key, Alloc *alloc)
{
    func_00626D48(key->text - 12, alloc);
    func_00626C70(alloc);
    func_00626C68(key);
}

extern "C" Entry *func_001E7B80(Owner *self, const char *name)
{
    struct {
        String key;
        u8 pad[12];
        Alloc alloc;
        u8 pad11[15];
        Iterator it;
        u8 pad24[12];
        Iterator end;
    } local;
    Alloc *alloc = &local.alloc;
    func_00627128(&local.key, name, alloc);
    func_004CA3A8(&local.it, &self->table->tree, &local.key);
    Table *table = self->table;
    /* matching device: prepare the key before comparing iterators. */
    register String *key asm("a1") = &local.key;
    local.end.node = table->tree.head;
    /* matching device: adjust the table address in place for the lookup. */
    register Tree *tree asm("a0") = &table->tree;
    if (local.it.node != local.end.node) {
        /* matching device: carry both arguments into the successful lookup. */
        asm("" : "+r"(tree), "+r"(key));
        Entry *value = func_004CC0C8(tree, *key);
        releaseKey(&local.key, alloc);
        return value;
    }
    releaseKey(&local.key, alloc);
    return 0;
}
