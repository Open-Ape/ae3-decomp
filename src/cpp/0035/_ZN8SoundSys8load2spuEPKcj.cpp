// SoundSys::load2spu(name, spuAddr): reads "/sound/se/<name>.bd" from the "bd" archive into an EE buffer, then
// streams it to SPU memory at spuAddr in 64 KB chunks through an IOP heap bounce buffer.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Iter;

extern "C" {
extern char D_0072BFB4;
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *a, const String *b) throw();
String *string_appendCharsN(String *s, const char *str, u32 n) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
void *fileReader(void) throw();
s32 FileReader_getDefaultAllocator(void *mgr) throw();
s32 FileReader_load(void *mgr, const char *path, s32 b, s32 c) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, const char *pat) throw();
s32 FileReader_free(void *mgr, const char *path) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
void *FileList_findData(Iter *it, const char *key) throw();
s32 FileList_findSize(Iter *it, const char *key) throw();
void *MemoryManager_allocate(s32 size, const char *file, const char *func) throw();
void MemoryManager_free(void *p) throw();
void *sceSifAllocIopHeap(u32 size) throw();
s32 sceSifFreeIopHeap(void *p) throw();
void *operator_new(s32) throw();
s32 Sound_construct(void *) throw();
s32 Sound_createState(void *) throw();
s32 Sound_sendToIop(void *, void *, void *, s32) throw();
s32 sg2_transferIopToSpu(void *, u32, s32) throw();
int sg2_getTransferState(s32) throw();
s32 sceGsSyncV(s32) throw();
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &o) { string_constructCopy(this, &o); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }

    String &append(const char *s) { return *string_appendCharsN(this, s, strlen(s)); }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String string_concat(const String &a, const String &b) throw();

inline String operator+(const String &a, const String &b) { return string_concat(a, b); }
inline String operator+(const String &a, const char *b)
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

static inline void *sound_mgr()
{
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    return D_006B3EB0;
}

class SoundSys {
public:
    static void load2spu(const char *name, unsigned int addr);
};

void SoundSys::load2spu(const char *name, unsigned int addr)
{
    String base("/sound/se");
    String dir = base + "/";
    u32 off = 0;
    String path = string_concat(dir, String(name)) + ".bd";

    Iter it;
    void *mgr = fileReader();
    FileReader_load(mgr, path.c_str(), FileReader_getDefaultAllocator(mgr), 0);
    FileReader_listDirectory(mgr, &it, base.c_str(), "bd");
    String key(name);
    void *data = FileList_findData(&it, key.c_str());
    s32 size = FileList_findSize(&it, key.c_str());

    void *buf = MemoryManager_allocate(size, path.c_str(), __PRETTY_FUNCTION__);
    memcpy(buf, data, size);
    s32 rem = size;
    u8 *p = (u8 *)buf;
    void *iop = sceSifAllocIopHeap(0x10000);
    while (rem > 0) {
        Sound_sendToIop(sound_mgr(), p, iop, 0x10000);
        s32 n = rem > 0x10000 ? 0x10000 : rem;
        s32 h = sg2_transferIopToSpu(iop, addr + off, n);
        while (sg2_getTransferState(h))
            sceGsSyncV(0);
        rem -= n;
        p += n;
        off += n;
    }
    sceSifFreeIopHeap(iop);
    MemoryManager_free(buf);
    FileReader_free(mgr, path.c_str());
}
