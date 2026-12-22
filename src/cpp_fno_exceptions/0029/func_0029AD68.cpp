#include "common.h"

/* Layouts inferred from the container accessors and the resource records. */
struct File { void *entries; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; };
struct Entry { const char *name; s32 other, value, size; };
struct Name { s128 lo, hi; };
struct Group { u32 field0, field4; };
struct Item { u8 pad[0x88]; void *resource; };

extern "C" {
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void func_0024DA28(File *);
void func_0024DAC0(File *);
s32 func_0024DBAC(File *);
s32 func_0024DBD0(File *);
const char *func_0024DBEC(File *);
void func_0024DC54(File *);
s32 func_0024DC68(File *);
s32 func_00252B3C(void **, const char *, s32, s32);
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_00252C18(void **);
void func_00252C38(void **);
void **func_00252E1C();
void func_0026D030(List *);
void func_0026D0D0(List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026DDC8(Reader *);
void func_0026DF38(Reader *, const char *, List *);
void func_0026DF50(Reader *);
Item *func_002A8F60(Group *, const Name *);
void func_002A8930(Item *, s32);
void func_002A8A74(Group *);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_0038D280(void *);
void func_001E825C(s32, s32, const char *, s32);
/* matching device: the matched definition takes a pointer; the value arrives here as s32. */
void func_0026DD4C(Reader *, s32);
/* matching device: the matched definition returns bool, which is ignored here. */
void func_00288498(s32, s32, s32);
/* matching device: the matched definition names only its first argument; this call passes four. */
Item *func_002A8DF4(Group *, const Name *, s32, s32);
void func_0035AB88(Name *, const char *);
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u32 strlen(const char *);
extern void *D_00649910, *D_006A3318, *D_006A331C;
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#else
extern u8 D_00647930;
#endif
extern const char *D_00692380[];
extern const char D_006F10F8[], D_006F1100[], D_006F1108[], D_006F1128[];
extern const char D_006F1148[], D_006F1158[], D_006F1160[], D_006F1168[];
}

struct FileIter : File {
    bool end() { return func_0024DBAC(this); }
    void next() { func_0024DC54(this); }
    s32 data() { return func_0024DC68(this); }
    s32 size() { return func_0024DBD0(this); }
    const char *name() { return func_0024DBEC(this); }
};
struct ReaderObj : Reader {
    ReaderObj(s32 data) { func_0026DD4C(this, data); }
    ~ReaderObj() { func_0026DDC8(this); }
};
struct ListObj : List {
    ListObj() { func_0026D030(this); }
    ~ListObj() { func_0026D0D0(this); }
    s32 count() { return func_0026D120(this); }
    Entry *at(s32 i) { return func_0026D214(this, i); }
};
struct Owner {
    u8 pad[12];
    char path[128];
    s32 index;
    u8 pad90[0x84];
    Group *group;
};

extern "C" void func_0029AD68(Owner *self, s32 index)
{
    self->index = index;
    bool first = !D_00649910;
    func_00288498(24, 32, 32);
    void **mgr = func_00252E1C();
    if (index == 1) func_00252C38(mgr);
    strcpy(self->path, D_00692380[self->index]);
    strcat(self->path, D_006F10F8);
    s32 data = func_00252B3C(mgr, self->path, func_00252C18(mgr), 0);
    strcpy(self->path, D_00692380[self->index]);
    ReaderObj reader(data);
    Name key;
    ListObj list;
    Group *group = new Group;
    func_002A8A74(group);
    self->group = group;
    func_0026DF50(&reader);
    func_0026DF38(&reader, D_006F1100, &list);
    for (s32 i = 0; i < list.count(); ++i) {
        const char *name = list.at(i)->name;
        const char *suffix = name + strlen(name) - 2;
        if (!strcmp(suffix, D_006F1160) && !first) continue;
        if (!strcmp(suffix, D_006F1168) && first) continue;
        func_0035AB88(&key, name);
        func_002A8DF4(self->group, &key, list.at(i)->value, 24);
        Item *item = func_002A8F60(self->group, &key);
        func_002A8930(item, 0);
        func_0038D280(item->resource);
    }
    func_00252B3C(mgr, D_006F1108, func_00252C18(mgr), 0);
#ifdef VERSION_SCPS_15096
    if ((D_006354CC ^ 1) != 0)
#else
    if (!D_00647930)
#endif
        func_00252B3C(mgr, D_006F1128, func_00252C18(mgr), 0);
    FileIter file;
    FileIter *last = &file;
    func_0024DA28(last);
    func_00252BC4(mgr, last, D_006F1148, D_006F1158);
    FileIter *it = last;
    /* matching device: keep the iterator apart from the file pointer. */
    asm("" : "+r"(it));
    for (; !it->end(); it->next()) {
        s32 data = it->data();
        s32 size = it->size();
        func_001E825C(data, size, it->name(), 2);
    }
    last = it;
    if (self->index == 1) {
        func_002ABCA0(D_006A3318, 0.0f, 0.08f);
        func_002B8354(D_006A331C, 0.0f, 0.08f);
    }
    /* matching device: keep the copy back from the iterator as its own move. */
    asm("" : "+r"(it));
    func_0024DAC0(last);
}
