#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct FileBuf { s32 data; u32 size; void *allocator; };

extern "C" {
void *func_001DD6B0() throw();
void func_001DD930(FileBuf *, const char *, void *, u8) throw();
void func_001DDB60(FileBuf *) throw();
u32 strlen(const char *) throw();
void func_00626FB0(String *, const String *) throw();
String &func_00627600(String *, const char *, u32) throw();
extern void *func_0041B800(s32) throw();
extern s32 func_00361AD4(void *) throw();
extern s32 func_0035FE34(void *) throw();
extern void *D_006B3EB0;
extern s32 D_00697F10;
extern char D_0072BFB4;
extern char D_00715418[];
s32 func_00402E38(s32 a) throw();
s32 func_00360108(void *snd, s32 a, const char *s, s32 b) throw();
s32 func_003704E8(s32 a) throw();
s32 func_00369918(s32 a) throw();
s32 func_00402F18(s32 a, s32 b) throw();
s32 func_00360040(void *snd, s32 a, void *buf, s32 n) throw();
s32 func_003F6440(void *buf, s32 src, s32 n) throw();
int func_003F64B8(s32 id) throw();
s32 sceGsSyncV(s32) throw();
void *sceSifAllocIopHeap(s32) throw();
s32 func_0043DF80(void *) throw();
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &s) { func_00626FB0(this, &s); }
    ~String() { Alloc a; func_00626D48((Rep *)p - 1, &a); func_00626C70(&a); func_00626C68(this); }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

static inline void *getSound()
{
    if (D_006B3EB0 == 0) {
        void *p = func_0041B800(0x34);
        func_00361AD4(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        func_0035FE34(D_006B3EB0);
    }
    return D_006B3EB0;
}

static inline String operator+(const String &prefix, const char *suffix)
{
    String name(prefix);
    func_00627600(&name, suffix, strlen(suffix));
    return name;
}

/* Partial layout inferred from the two file loads and the sound handle lookup. */
struct Obj {
    u8 pad[0x14];
    FileBuf *header;
    s32 handle;
    u8 pad1C[8];
    s32 sound;
};

extern "C" s32 func_0036BE30(Obj *self, const char *header, const char *path, s32 arg)
{
    FileBuf *file = new FileBuf;
    func_001DD930(file, header, func_001DD6B0(), 0);
    self->header = file;
    self->handle = func_00402E38(file->data);
    FileBuf *samples = new FileBuf;
    func_001DD930(samples, path, func_001DD6B0(), 0);
    u32 size = samples->size;
    String name = String(D_00715418) + path;
    self->sound = func_00360108(getSound(), size, name.c_str(), arg);

    void *buf = sceSifAllocIopHeap(0x10000);
    s32 p = samples->data;
    u32 offset = 0;
    do {
        func_00360040(getSound(), p, buf, 0x10000);
        s32 h = func_003F6440(buf, func_00369918(func_003704E8(self->sound)) + offset, 0x10000);
        while (func_003F64B8(h) != 0)
            sceGsSyncV(0);
        offset += 0x10000;
        p += 0x10000;
    } while (offset < samples->size);
    func_0043DF80(buf);
    func_00402F18(self->handle, func_00369918(func_003704E8(self->sound)));
    func_001DDB60(samples);
    operator delete(samples);
    return self->handle;
}
