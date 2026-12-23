// SoundSys::load2spu(name, spuAddr): reads "/sound/se/<name>.bd" from the "bd" archive into an EE buffer, then
// streams it to SPU memory at spuAddr in 64 KB chunks through an IOP heap bounce buffer.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Iter;

extern "C" {
extern char D_0072BFB4;
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *a, const String *b) throw();
String *func_00627600(String *s, const char *str, u32 n) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
void *func_00252E1C(void) throw();
s32 func_00252C18(void *mgr) throw();
s32 func_00252B3C(void *mgr, const char *path, s32 b, s32 c) throw();
s32 func_00252BC4(void *mgr, Iter *it, const char *name, const char *pat) throw();
s32 func_00252B8C(void *mgr, const char *path) throw();
void func_0024DA28(Iter *it) throw();
void func_0024DAC0(Iter *it) throw();
void *func_0024DC84(Iter *it, const char *key) throw();
s32 func_0024DC9C(Iter *it, const char *key) throw();
void *func_0036EDAC(s32 size, const char *file, const char *func) throw();
void func_0036EDE8(void *p) throw();
void *sceSifAllocIopHeap(u32 size) throw();
s32 sceSifFreeIopHeap(void *p) throw();
void *func_0041B800(s32) throw();
s32 func_00361AD4(void *) throw();
s32 func_0035FE34(void *) throw();
s32 func_00360040(void *, void *, void *, s32) throw();
s32 func_003F6440(void *, u32, s32) throw();
int func_003F64B8(s32) throw();
s32 sceGsSyncV(s32) throw();
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }

    String &append(const char *s) { return *func_00627600(this, s, strlen(s)); }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String func_0049BF08(const String &a, const String &b) throw();

inline String operator+(const String &a, const String &b) { return func_0049BF08(a, b); }
inline String operator+(const String &a, const char *b)
{
    String s(a);
    s.append(b);
    return s;
}

struct Iter {
    s32 pad;
    Iter() { func_0024DA28(this); }
    ~Iter() { func_0024DAC0(this); }
};

static inline void *sound_mgr()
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

class SoundSys {
public:
    static void load2spu(const char *name, unsigned int addr);
};

void SoundSys::load2spu(const char *name, unsigned int addr)
{
    String base("/sound/se");
    String dir = base + "/";
    u32 off = 0;
    String path = func_0049BF08(dir, String(name)) + ".bd";

    Iter it;
    void *mgr = func_00252E1C();
    func_00252B3C(mgr, path.c_str(), func_00252C18(mgr), 0);
    func_00252BC4(mgr, &it, base.c_str(), "bd");
    String key(name);
    void *data = func_0024DC84(&it, key.c_str());
    s32 size = func_0024DC9C(&it, key.c_str());

    void *buf = func_0036EDAC(size, path.c_str(), __PRETTY_FUNCTION__);
    memcpy(buf, data, size);
    s32 rem = size;
    u8 *p = (u8 *)buf;
    void *iop = sceSifAllocIopHeap(0x10000);
    while (rem > 0) {
        func_00360040(sound_mgr(), p, iop, 0x10000);
        s32 n = rem > 0x10000 ? 0x10000 : rem;
        s32 h = func_003F6440(iop, addr + off, n);
        while (func_003F64B8(h))
            sceGsSyncV(0);
        rem -= n;
        p += n;
        off += n;
    }
    sceSifFreeIopHeap(iop);
    func_0036EDE8(buf);
    func_00252B8C(mgr, path.c_str());
}
