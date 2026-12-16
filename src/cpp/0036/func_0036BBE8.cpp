#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern void *func_0041B800(s32) throw();
extern s32 func_00361AD4(void *) throw();
extern s32 func_0035FE34(void *) throw();
extern void *D_006B3EB0;
extern s32 D_00697F10;
extern void *D_006981D0;
extern char D_0072BFB4;
extern char D_00715418[];
s32 func_00402E38(s32 a) throw();
s32 func_00360108(void *snd, s32 a, const char *s, s32 b) throw();
s32 func_00368C3C(void *p, s32 a, s32 b) throw();
s32 func_003704E8(s32 a) throw();
s32 func_00369918(s32 a) throw();
s32 func_00402F18(s32 a, s32 b) throw();
s32 func_00360040(void *snd, s32 a, void *buf, s32 n) throw();
s32 func_003F6440(void *buf, s32 src, s32 n) throw();
int func_003F64B8(s32 id) throw();
s32 sceGsSyncV(s32) throw();
void *sceSifAllocIopHeap(s32) throw();
s32 func_0043DF80(void *) throw();
void func_00627128(String *s, const char *str, Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

struct String {
    char *p;
    String(const char *s) { Alloc a; func_00627128(this, s, &a); }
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

struct Obj {
    u8 pad0[0x18];
    s32 x18;
    u8 pad1C[0x8];
    s32 x24;
    s32 x28;
};

extern "C" s32 func_0036BBE8(Obj *self, s32 id, s32 src, s32 size, s32 b, bool flag)
{
    self->x28 = id;
    self->x18 = func_00402E38(id);
    String str(D_00715418);
    self->x24 = func_00360108(getSound(), size, str.c_str(), b);
    if (flag) {
        func_00368C3C(D_006981D0, src, size);
    } else if (src != 0) {
        s32 p = src;
        void *buf = sceSifAllocIopHeap(0x10000);
        s32 rem = size;
        s32 off = 0;
        while (rem > 0) {
            func_00360040(getSound(), p, buf, 0x10000);
            s32 n = rem > 0x10000 ? 0x10000 : rem;
            s32 h = func_003F6440(buf, func_00369918(func_003704E8(self->x24)) + off, n);
            while (func_003F64B8(h) != 0) {
                sceGsSyncV(0);
            }
            p += n;
            off += n;
            rem -= n;
        }
        func_0043DF80(buf);
    }
    func_00402F18(self->x18, func_00369918(func_003704E8(self->x24)));
    return self->x18;
}
