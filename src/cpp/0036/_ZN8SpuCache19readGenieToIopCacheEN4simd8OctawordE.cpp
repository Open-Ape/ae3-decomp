// SpuCache::readGenieToIopCache(simd::Octaword): if the cache has a destination (this->info->dest), builds the
// archive path D_00715098 + D_00715090 + name + D_007150A8 (GCC 3.2 COW std::string), opens it through the archive
// manager, looks up the entry named by the Octaword (a 32-byte name), copies its data into a fresh IOP-side buffer
// (MemoryManager_allocate), creates the SPU transfer singleton on first use and sends the buffer to this->info->dest, then
// frees the buffer and closes the archive.
#include "common.h"
typedef unsigned int size_t;

extern "C" u32 strlen(const char *) throw();
extern "C" void *memcpy(void *, const void *, u32) throw();

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Iter;

extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *s, const String *src) throw();
String *string_appendCharsN(String *s, const char *str, u32 n) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
void *fileReader(void) throw();
s32 FileReader_getDefaultAllocator(void *mgr) throw();
s32 FileReader_load(void *mgr, const char *path, s32 n, s32 z) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, const char *pat) throw();
s32 FileReader_free(void *mgr, const char *path) throw();
s32 FileList_findData(Iter *it, const char *key) throw();
s32 FileList_findSize(Iter *it, const char *key) throw();
void *MemoryManager_allocate(s32 size, const char *name, const char *tag) throw();
void MemoryManager_free(void *p) throw();
void *operator_new(size_t) throw();
extern char D_0072BFB4;
extern char D_00715090[];
extern char D_00715098[];
extern char D_007150A8[];
extern char D_007150B0[];
extern char D_00715058[];
extern s32 D_00697F10;
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &s) { string_constructCopy(this, &s); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
    String &append(const char *s) { return *string_appendCharsN(this, s, strlen(s)); }
} __attribute__((aligned(16)));

extern "C" String string_concat(const String &a, const String &b) throw();
static inline String operator+(const String &a, const String &b) { return string_concat(a, b); }
static inline String operator+(const String &a, const char *b)
{
    String s(a);
    s.append(b);
    return s;
}

struct Iter {
    s32 pad;
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
};

struct SpuXfer {
    char pad[0x34];
    static void *operator new(size_t n) { return operator_new(n); }
    SpuXfer();
    void init();
    void send(void *buf, s32 dest, s32 size);
};

extern "C" {
void Sound_construct(SpuXfer *x) throw();
void Sound_createState(SpuXfer *x) throw();
s32 Sound_sendToIop(SpuXfer *x, void *buf, s32 dest, s32 size) throw();
extern SpuXfer *D_006B3EB0;
}
inline SpuXfer::SpuXfer() { Sound_construct(this); }

namespace simd {
struct Octaword {
    u128 q[2];
};
}

struct CacheInfo { s32 pad[5]; s32 dest; };

struct SpuCache {
    CacheInfo *info;
    void readGenieToIopCache(simd::Octaword name);
};

void SpuCache::readGenieToIopCache(simd::Octaword name)
{
    if (info->dest == 0) {
        return;
    }
    String key((const char *)&name);
    Iter it;
    void *mgr = fileReader();
    String base(D_00715098);
    String dir(base);
    dir.append(D_00715090);
    String path = dir + key + String(D_007150A8);
    FileReader_load(mgr, path.c_str(), FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &it, base.c_str(), D_007150B0);
    s32 data = FileList_findData(&it, key.c_str());
    s32 size = FileList_findSize(&it, key.c_str());
    void *buf = MemoryManager_allocate(size, key.c_str(), D_00715058);
    memcpy(buf, (void *)data, size);
    if (D_006B3EB0 == 0) {
        D_006B3EB0 = new SpuXfer;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    Sound_sendToIop(D_006B3EB0, buf, info->dest, size);
    MemoryManager_free(buf);
    FileReader_free(mgr, path.c_str());
}
