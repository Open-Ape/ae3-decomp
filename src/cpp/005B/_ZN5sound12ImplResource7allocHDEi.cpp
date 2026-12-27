// void sound::ImplResource::allocHD(int): loads "/sound/se/<name>.hd" through the file manager, finds the entry
// <name> in the "hd" archive of "/sound/se", copies it into the resource's buffer (allocated on first use, tagged
// "SoundResource:<name>") and keeps the handle vab_open returns for it.
// Notes: c_str() stores the terminator through a char_traits::assign-style reference helper, which makes
// D_0072BFB4 addressable (alias set 0, as with libstdc++'s _Rep::_S_terminal) and gives the sched2 order after the
// hd store. The allocator default argument of the "SoundResource:" string has an empty inline destructor (Alloc2,
// a base of Alloc so the temporary shares Alloc's stack slot), so retail never calls allocator_destruct_Char for it.
#include "common.h"

typedef unsigned int size_t;
extern "C" size_t strlen(const char *) throw();
extern "C" void *memcpy(void *, const void *, size_t) throw();

struct Alloc2 { Alloc2() throw() {} ~Alloc2() throw() {} } __attribute__((aligned(16)));
struct Alloc : Alloc2 { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
struct String;
struct TStr;
extern "C" {
extern Rep D_00772900;
extern char D_0072BFB4;
extern char D_00713CA8[];
extern char D_00713CC0[];
extern char D_00713CF0[];
extern char D_00713CF8[];
extern char D_00713D00[];
extern char D_00713D28[];
void string_constructWithCString(TStr *s, const char *p, const Alloc &a) throw();
void string_destruct(TStr *s) throw();
String *string_assignCharsN(String *s, const char *p, size_t n) throw();
String *string_assign(String *s, const TStr &o) throw();
void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
}
inline void char_assign(char &a, const char &b) { a = b; }
struct Hider {
    char *p;
    Hider(char *d, const Alloc &) : p(d) {}
    ~Hider() throw();
};
extern "C" void allocator_destruct_base_Char(Hider *h) throw();
inline Hider::~Hider() throw() { allocator_destruct_base_Char(this); }

struct String {
    Hider h;
    String() : h(D_00772900.refcopy(), Alloc()) {}
    ~String() { string_Rep_M_dispose(rep(), get_allocator()); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    size_t size() const { return rep()->len; }
    const char *c_str() const { size_t n = size(); char_assign(h.p[n], D_0072BFB4); return h.p; }
    String &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
    String &operator=(const TStr &o) { string_assign(this, o); return *this; }
    const TStr &str() const { return *(const TStr *)this; }
} __attribute__((aligned(16)));

// Temporaries: destroyed by the out-of-line std::string destructor.
struct TStr {
    char *p;
    TStr(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    ~TStr() { string_destruct(this); }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    const char *c_str() const { size_t n = rep()->len; char_assign(p[n], D_0072BFB4); return p; }
} __attribute__((aligned(16)));
struct TStr2 : TStr {
    TStr2(const char *s, const Alloc2 &a = Alloc2()) : TStr(s, *(const Alloc *)&a) {}
};
// operator+(const string &, const char *) and operator+(const string &, const string &)
extern "C" TStr string_concat_StringAndCString(const TStr &a, const char *b) throw();
extern "C" TStr string_concat(const TStr &a, const TStr &b) throw();

// std::string member of the resource (no alignment of its own).
struct NameStr {
    char *p;
    const char *c_str() const { size_t n = ((Rep *)p)[-1].len; char_assign(p[n], D_0072BFB4); return p; }
    const TStr &str() const { return *(const TStr *)this; }
};

struct Iter {
    s128 q;
    Iter();
    ~Iter();
};
extern "C" void FileList_construct(Iter *it) throw();
extern "C" void FileList_destruct(Iter *it) throw();
inline Iter::Iter() { FileList_construct(this); }
inline Iter::~Iter() { FileList_destruct(this); }

struct FileMgr;
extern "C" {
FileMgr *fileReader(void) throw();
s32 FileReader_exists(FileMgr *m, const char *path) throw();
s32 FileReader_getDefaultAllocator(FileMgr *m) throw();
s32 FileReader_load(FileMgr *m, const char *path, s32 buf, s32 flag) throw();
s32 FileReader_listDirectory(FileMgr *m, Iter *it, const char *dir, const char *ext) throw();
s32 FileReader_free(FileMgr *m, const char *path) throw();
void *FileList_findData(Iter *it, const char *name) throw();
s32 FileList_findSize(Iter *it, const char *name) throw();
void *MemoryManager_allocate(s32 size, const char *tag, const char *func) throw();
s32 vab_open(void *hd) throw();
}

namespace sound {
struct ImplResource {
    NameStr name;
    s32 hd;
    s32 pad8[4];
    void *buf;
    u8 owned;
    void allocHD(int);
};
}

void sound::ImplResource::allocHD(int)
{
    FileMgr *m = fileReader();
    Iter it;
    String path;
    String dir;
    dir = D_00713CA8;
    {
        TStr base = string_concat_StringAndCString(dir.str(), D_00713CF0);
        path = string_concat(string_concat(base, name.str()), TStr(D_00713CF8));
    }
    if (FileReader_exists(m, path.c_str())) {
        FileReader_load(m, path.c_str(), FileReader_getDefaultAllocator(m), 0);
        FileReader_listDirectory(m, &it, dir.c_str(), D_00713CC0);
        void *data = FileList_findData(&it, name.c_str());
        s32 size = FileList_findSize(&it, name.c_str());
        if (buf == 0) {
            buf = MemoryManager_allocate(size, string_concat(TStr2(D_00713D28), name.str()).c_str(), D_00713D00);
            owned = 1;
        }
        memcpy(buf, data, size);
        hd = vab_open(buf);
        FileReader_free(m, path.c_str());
    }
}
