#include "common.h"
#include "m2c_ee_packed.h"

/* Loads the clips of every matching archive in a folder into the clip map, sets up the viewer layer and
 * camera, then stops five named clips and hides three of them. Names are inferred from the calls. */

typedef s128 Vec4;
static inline Vec4 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };
struct Rep;
struct Alloc;
struct String;
struct Clip;
struct Entry;
struct Map;
struct Node;
struct Iterator;
struct Manager;
struct ClipDef { const char *name; s32 unk4; const char *path; };
struct ClipList;
struct Archive;
struct FileWalk;
struct Handle;

extern "C" {
extern s32 D_006A3318, D_006A331C;
/* matching device: the shared instance pointer is a weak symbol, as a template static member would be. */
extern Manager *D_006A5B08 __attribute__((weak));
extern const char D_006F44E0[], D_006F44E8[], D_006F44F0[], D_006F44F8[], D_006F4500[], D_006F4518[];
extern const char D_006F4530[], D_006F4548[], D_006F4560[], D_006F4570[], D_006F4580[];
/* matching device: some of these return a struct or take references here where the matched definitions take
 * pointers. */
void func_00626C68(String *) throw();
void func_00626C70(Alloc *) throw();
void func_00626D48(Rep *, const Alloc &) throw();
void func_00627128(void *, const char *, const Alloc &) throw();
void func_006271F8(String *) throw();
s32 func_00627E60(const String *, const String *) throw();
void func_0024DA28(FileWalk *) throw();
void func_0024DAC0(FileWalk *) throw();
s32 func_0024DBAC(FileWalk *) throw();
const char *func_0024DBEC(FileWalk *) throw();
void func_0024DC54(FileWalk *) throw();
const char *func_0024DC68(FileWalk *) throw();
void *func_00252E1C() throw();
s32 func_00252BC4(void *, FileWalk *, const char *, const char *) throw();
void func_00288498(s32, s32, s32) throw();
void func_0026CC74(s32) throw();
void func_0026D030(ClipList *) throw();
void func_0026D0D0(ClipList *) throw();
s32 func_0026D120(ClipList *) throw();
ClipDef *func_0026D214(ClipList *, s32) throw();
void func_0026DD4C(Archive *, const char *) throw();
void func_0026DDC8(Archive *) throw();
void func_0026DF38(Archive *, const char *, ClipList *) throw();
Entry *&func_0053C444(Map *, const void *) throw();
Iterator func_0053C52C(Map *, const String &) throw();
void func_0053C5E4(Iterator *, Node *) throw();
void func_0038ADB4(Manager *) throw();
s32 func_0038AE10(Manager *, s32, s32) throw();
void func_0038B164(Manager *, s32, f32) throw();
void func_0038B1A0(Manager *, s32, f32, f32, f32, f32) throw();
void func_0038B5C0(Manager *, s32, const char *, void *, const Name &) throw();
s32 func_0038BB5C(Manager *, s32) throw();
f32 func_0038BB7C(Manager *, s32, f32) throw();
void func_0038BC28(Manager *, s32, Vec4) throw();
void func_0038BD08(Manager *, s32, Vec4) throw();
void func_0038D280(Clip *) throw();
void func_0038D2DC(Clip *, const char *) throw();
void func_0038D610(Clip *, s32) throw();
void func_0038DA5C(Clip *, s32) throw();
void func_0038E364(Clip *, s32) throw();
void func_0038DBF8(Clip *, f32, u8) throw();
void func_0038EBB8(Clip *, f32, f32) throw();
void func_002ABCA0(s32, f32, f32) throw();
void func_002B8354(s32, f32, f32) throw();
void func_001E222C() throw();
void func_001E85CC(const char *, void *) throw();
Handle *func_003704E8(s32) throw();
void func_001E48FC(Handle *, const Name &) throw();
void func_001E7484(Handle *, s32) throw();
void func_001E744C(Handle *, s32) throw();
void func_001E45AC(Handle *, s32) throw();
void func_001E45B8(Handle *, s32) throw();
void func_001E611C(Handle *) throw();
Name Octaword_fromText(const char *) throw();
}

struct Alloc { char unused; } __attribute__((aligned(16)));
struct Rep { s32 length, capacity, refs; };
/* matching device: the destructor body is an explicit member so that the strings share stack slots. */
struct String {
    char *text;
    void drop() throw()
    {
        Alloc a;
        func_00626D48(&((Rep *)text)[-1], a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

static inline bool equal(const String &a, const String &b) throw() { return func_00627E60(&a, &b) == 0; }

struct Clip {
    void *f00, *f04, *f08, *f0C, *f10, *f14, *f18;
    Clip() throw() { f00 = 0; f08 = 0; f04 = 0; f0C = 0; f10 = 0; f14 = 0; }
};
struct Entry {
    Clip *clip;
    s32 count;
    bool active;
    Entry(Clip *c) throw() : clip(c), count(0), active(true) { }
};
struct Iterator {
    Node *node;
    Iterator(Node *n) throw() { func_0053C5E4(this, n); }
    Iterator(const Iterator &o) throw() : node(o.node) { }
} __attribute__((aligned(16)));
struct Map {
    Node *header;
    s32 unk4, unk8;
    Iterator find(const String &k) throw() { return func_0053C52C(this, k); }
    Iterator end() throw() { return Iterator(header); }
    Entry *&operator[](const String &k) throw() { return func_0053C444(this, &k); }
};
struct Manager {
    u8 bytes[0x1000];
    Manager() throw() { func_0038ADB4(this); }
};
struct FileWalk {
    void *p;
    FileWalk() throw() { func_0024DA28(this); }
};
struct Archive {
    s32 word;
} __attribute__((aligned(16)));
struct ClipList {
    void *data;
    s32 index;
    bool done(s32 count) const throw() { return index >= count; }
} __attribute__((aligned(16)));

struct Self {
    u8 pad00[8];
    const char *path;
    s32 layer;
    u8 pad10[0x50];
    u8 viewer[0x40];
    s32 group;
    u8 padA4[8];
    Map clips;
    bool loaded;
    u8 padB9[3];
    s32 camera;

    Entry *get(const String &key) throw()
    {
        /* The two iterators are only compared by a check that is compiled out. */
        Iterator found = clips.find(key);
        Iterator last = clips.end();
        return clips[key];
    }
};
static inline void setup(Clip *clip, const char *path, s32 group) throw()
{
    func_0038D2DC(clip, path);
    func_0038D610(clip, group);
    func_0038DA5C(clip, 4);
    func_0038E364(clip, 3);
    func_0038D280(clip);
}

extern "C" void func_0053AF98(Self *self)
{
    self->loaded = true;
    FileWalk walk;
    func_00252BC4(func_00252E1C(), &walk, self->path, D_006F44E0);
    func_00288498(0xE, 0x40, 0);
    self->group = 0xE;
    for (; !func_0024DBAC(&walk); func_0024DC54(&walk)) {
        String wanted;
        Alloc wa;
        func_00627128(&wanted, D_006F4570, wa);
        String actual;
        Alloc aa;
        func_00627128(&actual, func_0024DBEC(&walk), aa);
        /* matching device: the 64-bit flag keeps the byte mask on the comparison result. */
        s64 same = (u8)equal(wanted, actual);
        actual.drop();
        wanted.drop();
        if (same) {
            Archive archive;
            func_0026DD4C(&archive, func_0024DC68(&walk));
            ClipList list;
            func_0026D030(&list);
            list.index = 0;
            func_0026DF38(&archive, D_006F4580, &list);
            for (; !list.done(func_0026D120(&list)); list.index++) {
                Clip *clip = new Clip;
                {
                    String key;
                    Alloc a;
                    func_00627128(&key, func_0026D214(&list, list.index)->name, a);
                    Entry *entry = new Entry(clip);
                    self->clips[key] = entry;
                    func_006271F8(&key);
                }
                setup(clip, func_0026D214(&list, list.index)->path, self->group);
            }
            func_0026D0D0(&list);
            func_0026DDC8(&archive);
        }
    }
    if (!D_006A5B08)
        D_006A5B08 = new Manager;
    Manager *manager = D_006A5B08;
    self->layer = func_0038AE10(manager, 3, 3);
    func_001E222C();
    func_0038B5C0(manager, self->layer, D_006F44F0, self->viewer, Octaword_fromText(D_006F44E8));
    func_001E85CC(D_006F44F8, self->viewer);
    self->camera = func_0038BB5C(manager, self->layer);
    func_001E48FC(func_003704E8(self->camera), Octaword_fromText(D_006F44E8));
    func_001E7484(func_003704E8(self->camera), 0);
    func_001E744C(func_003704E8(self->camera), 0);
    func_001E45AC(func_003704E8(self->camera), 1);
    func_001E45B8(func_003704E8(self->camera), 1);
#ifndef VERSION_SCPS_15096
    func_001E611C(func_003704E8(self->camera));
#endif
    func_0038B164(manager, self->layer, 0.0f);
    func_0038B1A0(manager, self->layer, 0.06f, 0.66f, 0.94f, 0.94f);
    func_0038BC28(manager, self->layer, vec4(0.7f, 0.7f, 1.0f, 0.0f));
    func_0038BD08(manager, self->layer, vec4(0.0234375f, 0.017857142f, 1.0f, 0.0f));
    func_0038BB7C(manager, self->layer, 1.0f);
    func_002ABCA0(D_006A3318, 0.0f, 0.083f);
    func_002B8354(D_006A331C, 0.0f, 0.083f);
    func_0026CC74(0);
    {
        String a;
        Alloc aa;
        func_00627128(&a, D_006F4518, aa);
        Entry *first = self->get(a);
        String b;
        Alloc ba;
        func_00627128(&b, D_006F4530, ba);
        Entry *second = self->get(b);
        String c;
        Alloc ca;
        func_00627128(&c, D_006F4500, ca);
        self->get(c)->active = false;
        second->active = false;
        first->active = false;
        c.drop();
        b.drop();
        a.drop();
    }
    {
        String key;
        Alloc a;
        func_00627128(&key, D_006F4530, a);
        Entry *entry = self->get(key);
        func_0038DBF8(entry->clip, 0.0f, 0);
        func_0038EBB8(entry->clip, -2.0f, 0.0f);
        key.drop();
    }
    {
        String key;
        Alloc a;
        func_00627128(&key, D_006F4500, a);
        Entry *entry = self->get(key);
        func_0038DBF8(entry->clip, 0.0f, 0);
        func_0038EBB8(entry->clip, -2.0f, 0.0f);
        key.drop();
    }
    {
        String key;
        Alloc a;
        func_00627128(&key, D_006F4548, a);
        Entry *entry = self->get(key);
        func_0038DBF8(entry->clip, 0.0f, 0);
        func_0038EBB8(entry->clip, -2.0f, 0.0f);
        key.drop();
    }
    {
        String key;
        Alloc a;
        func_00627128(&key, D_006F4518, a);
        Entry *entry = self->get(key);
        func_0038DBF8(entry->clip, 0.0f, 0);
        func_0038EBB8(entry->clip, -2.0f, 0.0f);
        key.drop();
    }
    {
        String key;
        Alloc a;
        func_00627128(&key, D_006F4560, a);
        Entry *entry = self->get(key);
        func_0038DBF8(entry->clip, 0.0f, 0);
        func_0038EBB8(entry->clip, -2.0f, 0.0f);
        key.drop();
    }
    func_0024DAC0(&walk);
}
