#include "common.h"

/* matching device: -fforce-addr keeps the vector address live during insertion. */

inline void *operator new(unsigned int, void *address) throw() { return address; }

struct Name {
    u128 a, b;
};

struct Object {
    u8 pad[0x10];
    Name name;
    u8 pad30[0x10];
    const char *kind;
};

struct Entry {
    Name name;
    Object *obj;

    Entry(const Name &n, Object *o) : name(n), obj(o) {}
};

struct EntryList;
extern "C" {
extern const char D_006E6D38[];
s32 strcmp(const char *a, const char *b);
void vector_insert_StrDemoLauncher(EntryList *v, Entry *pos, Entry *e);
}

struct EntryList {
    Entry *begin_;
    Entry *end_;
    Entry *cap_;

    void push_back(Entry &x)
    {
        Entry *end = end_;
        Object *object = x.obj;

        if (end != cap_) {
            new (end) Entry(x.name, object);
            end_ = end + 1;
        } else {
            vector_insert_StrDemoLauncher(this, end, &x);
        }
    }
};

struct Registry {
    s32 pad0;
    EntryList list;
};

/* Registers the object when its kind matches. */
extern "C" void StrDemoLauncherCollector_visit(Registry *self, Object *obj)
{
    /* matching device: load the kind through t7 before passing it to strcmp. */
    register const char *name asm("t7") = obj->kind;
    asm("" : "+r"(name));

    if (strcmp(name, D_006E6D38) == 0) {
        Entry e(obj->name, obj);
        self->list.push_back(e);
    }
}
