/* Loads the packages of a screen, uploads their textures and creates one list item for each requested entry of the
   layout file. The vector of rows follows the shape of the library's reserve and push_back.
   matching device: -fforce-addr and -fno-exceptions, as in the other files of this folder. */
#include "common.h"

/* Layouts inferred from the calls and the member offsets. */
struct File { void *entries; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
/* matching device: the result is unused and declared void here; the definition returns s32. */
void func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
}
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; };
struct Entry { const char *name; s32 other, value, size; };
struct Name { s128 lo, hi; };
struct Group { u32 field0, field4; };
struct Item { u8 pad[0x88]; void *resource; };
extern "C" {
s32 func_0024DBAC(File *);
s32 func_0024DC68(File *);
s32 func_0024DBD0(File *);
const char *func_0024DBEC(File *);
void func_0024DC54(File *);
void func_00252C38(void **);
void func_0026DD4C(Reader *, s32);
void func_0026D030(List *);
void func_0026DF38(Reader *, const char *, List *);
s32 func_0026D120(List *);
Entry *func_0026D214(List *, s32);
void func_0026D0D0(List *);
void func_0026DDC8(Reader *);
void func_0026DF50(Reader *);
s32 strcmp(const char *, const char *);
/* matching device: the result is unused and declared void here; another caller tests it. */
void func_00288498(s32, s32, s32);
void func_0035AB88(Name *, const char *);
/* matching device: the key, data and size are passed here; the definition takes only the object. */
Item *func_002A8DF4(Group *, const Name *, s32, s32);
Item *func_002A8F60(Group *, const Name *);
void func_002A8930(Item *, s32);
void func_0038D280(void *);
}
struct Input { const char *name; s32 pad[3], index; };
struct Row {
    Item *item;
    s32 state, index;
    Row(Item *i, s32 s, s32 n) : item(i), state(s), index(n) {}
    /* matching device: written out, the copy moves the three words in member order. */
    Row(const Row &o) : item(o.item), state(o.state), index(o.index) {}
};
struct Rows;
extern "C" {
/* matching device: the file data is passed as a second argument here; the definition takes one. */
void func_00229254(void *, s32);
void *malloc(u32);
/* matching device: the size is unsigned here; the definition takes s32. */
void *func_0044E280(u32);
/* matching device: a fourth tag argument is passed here; the definition takes three. */
Row *func_004EB208(Row *, Row *, Row *, s32);
/* matching device: the count is unsigned here; the definition takes s32. */
void func_004EB550(Row *, u32);
void func_004EB248(Rows *, Row *, const Row &);
extern const char D_006E5090[], D_006E50A8[], D_006E50C0[], D_006E50E0[];
extern const char D_006E5100[], D_006E5110[], D_006E5118[], D_006E5138[], D_006E5140[];
}
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
template <class T> inline void destroy(T *a, T *b)
{
    for (; a != b; ++a)
        a->~T();
}
struct Alloc {
    static void *allocate(u32 n)
    {
        void *r = malloc(n);
        if (r == 0)
            r = func_0044E280(n);
        return r;
    }
};
struct Rows {
    Row *first, *last, *limit;
    u32 size() const { return u32(last - first); }
    u32 capacity() const { return u32(limit - first); }
    static Row *allocate(u32 n) { return n != 0 ? (Row *)Alloc::allocate(n * sizeof(Row)) : 0; }
    Row *allocate_and_copy(u32 n, Row *a, Row *b)
    {
        Row *r = allocate(n);
        func_004EB208(a, b, r, 0);
        return r;
    }
    void reserve(u32 n)
    {
        if (capacity() < n) {
            const u32 old = size();
            Row *t = allocate_and_copy(n, first, last);
            destroy(first, last);
            func_004EB550(first, limit - first);
            first = t;
            last = t + old;
            limit = first + n;
        }
    }
    void push_back(const Row &x)
    {
        if (last != limit) {
            new ((void *)last) Row(x);
            ++last;
        } else {
            func_004EB248(this, last, x);
        }
    }
};
struct Owner {
    u8 pad[12];
    Group group;
    void *data;
    Rows rows;
    u8 gap[8];
    Input *input;
    s32 count;
};
struct Archive {
    File f;
    Archive() { func_0024DA28(&f); }
    ~Archive() { func_0024DAC0(&f); }
    bool done() { return func_0024DBAC(&f); }
    void next() { func_0024DC54(&f); }
    s32 data() { return func_0024DC68(&f); }
    s32 size() { return func_0024DBD0(&f); }
    const char *name() { return func_0024DBEC(&f); }
};
struct Parser {
    Reader r;
    Parser(s32 data) { func_0026DD4C(&r, data); }
    ~Parser() { func_0026DDC8(&r); }
};
struct Entries {
    List l;
    Entries() { func_0026D030(&l); }
    ~Entries() { func_0026D0D0(&l); }
};

extern "C" void func_00222CF0(Owner *self, Input *input, s32 count)
{
    self->input = input;
    self->count = count;
    func_00288498(24, 24, 32);
    void **mgr = func_00252E1C();
    func_00252C38(mgr);
    func_00229254(&self->data, func_00252B3C(mgr, D_006E5090, func_00252C18(mgr), 0));
    func_00252B8C(mgr, D_006E50A8);
    func_00252B3C(mgr, D_006E50C0, func_00252C18(mgr), 0);
    func_00252B3C(mgr, D_006E50E0, func_00252C18(mgr), 0);
    Archive file;
    func_00252BC4(mgr, &file.f, D_006E5100, D_006E5110);
    while (!file.done()) {
        s32 data = file.data();
        s32 size = file.size();
        func_001E825C(data, size, file.name(), 2);
        file.next();
    }
    Parser reader(func_00252B3C(mgr, D_006E5118, func_00252C18(mgr), 0));
    func_0026DF50(&reader.r);
    Entries list;
    func_0026DF38(&reader.r, D_006E5138, &list.l);
    for (s32 i = 0; i < func_0026D120(&list.l); ++i) {
        if (!strcmp(func_0026D214(&list.l, i)->name, D_006E5140)) {
            s32 data = func_0026D214(&list.l, i)->value;
            self->rows.reserve(self->count);
            for (s32 j = 0; j < self->count; ++j) {
                Name key;
                func_0035AB88(&key, input[j].name);
                func_002A8DF4(&self->group, &key, data, 24);
                Item *item = func_002A8F60(&self->group, &key);
                func_002A8930(item, 0);
                self->rows.push_back(Row(item, 0, input[j].index));
                if (j == 0)
                    func_0038D280(item->resource);
            }
        } else {
            Name key;
            func_0035AB88(&key, func_0026D214(&list.l, i)->name);
            Item *item = func_002A8DF4(&self->group, &key, func_0026D214(&list.l, i)->value, 24);
            func_0038D280(item->resource);
            func_002A8930(item, 0);
        }
    }
}
