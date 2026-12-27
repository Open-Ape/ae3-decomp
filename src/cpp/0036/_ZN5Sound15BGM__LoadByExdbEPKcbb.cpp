// Sound::BGM__LoadByExdb(name, from_files, flag): looks the BGM up in the exdb, builds the bgm object and,
// when from_files is set, mounts the archives named in the entry and loads the sound data from them.
// std::string shapes follow GCC 3.2 libstdc++ (COW string, placeholder names). assign (operator=) and
// append return basic_string& as in libstdc++; the returned value in v0 matters for the scheduling of the
// first constructor's arguments.
// s80/s90 are const: a readonly type cannot reuse the freed temp slot at 0x70, which puts s70 there.
// The zero inits of data3/size3 sit after the second split (sltu flag + delay-slot stores).
// The !files call takes a2/a3/t0/t2 from variables that are only set (to 0) under an earlier `if (!files)`;
// because that set does not dominate the use they stay separate values, and a1 (a literal 0) is set last.
#include "common.h"

struct Name { u128 a, b; };
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
struct String;
struct Vec;
struct Iter;

extern "C" {
extern Rep D_00772900;
extern const char D_0072BFB4;
extern char D_00714060[];
extern char D_00714070[];
extern char D_00714140[];
extern char D_00714148[];
extern char D_00714180[];
extern char D_00714190[];
extern char D_00714198[];
extern char D_007141A0[];
extern char D_007141A8[];
extern char D_007141C0[];
Name Octaword_fromText(const char *s) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *s, const String *o) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
String &string_assign(String *s, const String &o) throw();
String &string_appendCharsN(String *s, const char *str, u32 n) throw();
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
s32 std_throw_out_of_range(const char *) throw();
void vector_destroyPointers_String(String *a, String *b, s32 c) throw();
void StringVector_free(String *a, s32 n) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
void *fileReader(void) throw();
s32 FileReader_getDefaultAllocator(void *mgr) throw();
s32 FileReader_load(void *mgr, const char *path, s32 a, s32 b) throw();
s32 FileReader_free(void *mgr, const char *path) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, const char *pat) throw();
void *FileList_findData(Iter *it, const char *key) throw();
s32 FileList_findSize(Iter *it, const char *key) throw();
void *MemoryManager_allocate(s32 size, const char *file, const char *func) throw();
s32 loadedMusicBanks_contains(const char *s) throw();
s32 SHandle_h2p(s32 a) throw();
s32 CTask_getFolder(s32 a, const char *s) throw();
void *operator_new(s32 size) throw();
void BgmTask_construct(void *p, void *e) throw();
s32 CTask_AddTask(s32 a, void *p) throw();
void BgmTask_load(s32 a, void *b, void *c, void *d, s32 e, const char *f, bool g) throw();
}

static inline void assign(char &c1, const char &c2) { c1 = c2; }

struct String {
    char *p;
    String()
    {
        Alloc a;
        p = D_00772900.refcopy();
        allocator_destruct_Char(&a);
    }
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &o) { string_constructCopy(this, &o); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const { u32 n = size(); assign(p[n], D_0072BFB4); return p; }
    String &operator=(const String &o) { return string_assign(this, o); }
    String &append(const char *s, u32 n) { return string_appendCharsN(this, s, n); }
    String &append(const char *s) { return append(s, strlen(s)); }
};

inline String operator+(const String &a, const char *b)
{
    String r(a);
    r.append(b);
    return r;
}
extern "C" String string_concat(const String &a, const String &b) throw();
inline String operator+(const String &a, const String &b) { return string_concat(a, b); }

struct Vec {
    String *start, *finish, *eos;
    u32 size() const { return finish - start; }
    String &at(u32 n)
    {
        if (n >= size())
            std_throw_out_of_range(D_00714190);
        return start[n];
    }
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
};
extern "C" Vec text_split(String s, s32 c) throw();
extern "C" String text_toLower(const String &s) throw();

struct Iter {
    s32 pad;
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
};

struct Entry {
    u8 pad0[0x20];
    char name20[0x40];
    char name60[0x20];
    char name80[0x20];
};
struct Sys {
    s32 a0, a4, a8, aC, a10, a14;
    void *db;
};
extern "C" Sys *D_00697F10;
extern "C" Entry *ExdbBgmDesc_findRow(void *db, Name n) throw();

class Sound {
public:
    s32 BGM__LoadByExdb(const char *name, bool files, bool flag);
};

s32 Sound::BGM__LoadByExdb(const char *name, bool files, bool flag)
{
    void *bank, *ext;
    s32 extSize;
    bool loop;
    if (!files) {
        bank = 0;
        ext = 0;
        extSize = 0;
        loop = false;
    }
    Entry *e = ExdbBgmDesc_findRow(D_00697F10->db, Octaword_fromText(name));
    String s20(e->name80);
    s32 r;
    s20 = text_toLower(s20);
    if (!files) {
        s32 s = SHandle_h2p(CTask_getFolder(SHandle_h2p(D_00697F10->aC), D_00714140));
        void *p = operator_new(0x40);
#ifdef VERSION_SCPS_15096
        BgmTask_construct(p, 0);
#else
        BgmTask_construct(p, e);
#endif
        r = CTask_AddTask(s, p);
        BgmTask_load(SHandle_h2p(r), 0, bank, ext, extSize, s20.c_str(), loop);
    } else {
        String s40(e->name60);
        s40 = text_toLower(s40);
        String s50(e->name20);
        s50 = text_toLower(s50);
        String s60(name);
        s60 = text_toLower(s60);
        const String s80(D_00714180);
        const String s90 = s80 + D_00714060;
        String s70;
        void *mgr = fileReader();
        Iter it;
        void *data1, *data2;
        s32 size1, size2;
        void *buf1, *buf2;
        void *data3;
        s32 size3;

        s70 = text_split(s20, '.').at(0);
        FileReader_load(mgr, (s90 + s20).c_str(), FileReader_getDefaultAllocator(mgr), 0);
        FileReader_listDirectory(mgr, &it, s80.c_str(), D_00714198);
        data1 = FileList_findData(&it, s70.c_str());
        size1 = FileList_findSize(&it, s70.c_str());

        s70 = text_split(s50, '.').at(0);
        data3 = 0;
        size3 = 0;
        FileReader_load(mgr, (s90 + s50).c_str(), FileReader_getDefaultAllocator(mgr), 0);
        FileReader_listDirectory(mgr, &it, s80.c_str(), D_007141A0);
        data2 = FileList_findData(&it, s70.c_str());
        size2 = FileList_findSize(&it, s70.c_str());
        buf1 = MemoryManager_allocate(size1, D_007141A8, D_00714148);
        buf2 = MemoryManager_allocate(size2, D_007141C0, D_00714148);
        memcpy(buf1, data1, size1);
        memcpy(buf2, data2, size2);
        FileReader_free(mgr, (s90 + s20).c_str());
        FileReader_free(mgr, (s90 + s50).c_str());

        s70 = text_split(s40, '.').at(0);
        if (!loadedMusicBanks_contains(s40.c_str())) {
            FileReader_load(mgr, (s90 + s40).c_str(), FileReader_getDefaultAllocator(mgr), 0);
            FileReader_listDirectory(mgr, &it, s80.c_str(), D_00714070);
            data3 = FileList_findData(&it, s70.c_str());
            size3 = FileList_findSize(&it, s70.c_str());
        }
        {
            s32 s = SHandle_h2p(CTask_getFolder(SHandle_h2p(D_00697F10->aC), D_00714140));
            void *p = operator_new(0x40);
            BgmTask_construct(p, e);
            r = CTask_AddTask(s, p);
            BgmTask_load(SHandle_h2p(r), buf2, buf1, data3, size3, s20.c_str(), flag);
        }
        FileReader_free(mgr, (s90 + s40).c_str());
    }
    return r;
}
