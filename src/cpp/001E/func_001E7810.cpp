#include "common.h"

/* Inferred GCC copy-on-write string layout. The representation precedes the text. */
struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep {
    u32 length, capacity;
    s32 refs;
    char *grab() { ++refs; return (char *)(this + 1); }
};
struct String;
extern "C" {
extern char D_0072BFB4;
extern Rep D_00772900;
extern const char D_006DB830[];
void func_00627128(String *, const char *, const Alloc *) throw();
String &func_00627550(String *, const String *);
void func_00626D48(Rep *, const Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
char *strncpy(char *, const char *, u32);
}
struct String {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    const char *c_str() const {
        p[rep()->length] = D_0072BFB4;
        return p;
    }
} __attribute__((aligned(16)));
static inline void destroy(String *s)
{
    Alloc a;
    func_00626D48(s->rep(), &a);
    func_00626C70(&a);
    func_00626C68(s);
}
struct Entry { s32 kind, text; };
struct List { u32 count; s32 first; };
struct Header { u8 pad[0x1C]; s32 entries; u8 pad20[4]; s32 texts; };
struct Data { u8 pad[0xC]; Header *header; };
struct Table { u8 pad[0x14]; Data *data; };
extern "C" List *func_001E7C60(Table *, s32, u32);

/* Joins the text entries of one list into a string and copies it to the caller's buffer. */
extern "C" void func_001E7810(Table *self, s32 key, char *out, s32 size)
{
    String s;
    {
        Alloc a;
        s.p = D_00772900.grab();
        func_00626C70(&a);
    }
    List *list = func_001E7C60(self, key, 0);
    if (list) {
        Entry *entry = (Entry *)(self->data->header->entries + list->first);
        for (u32 i = 0; i < list->count; ++i, ++entry) {
            if (entry->kind == 1) {
                Alloc a;
                String t;
                func_00627128(&t, (const char *)(self->data->header->texts + entry->text), &a);
                func_00627550(&s, &t);
                destroy(&t);
            }
        }
        strncpy(out, s.c_str(), size - 1);
    } else {
        strncpy(out, D_006DB830, size - 1);
    }
    destroy(&s);
}
