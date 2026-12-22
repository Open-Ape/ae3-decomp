#include "common.h"

struct File { void *entries; u8 pad[12]; };
extern "C" {
void func_0024DA28(File *);
void func_0024DAC0(File *);
void **func_00252E1C();
s32 func_00252BC4(void **, File *, const char *, const char *);
s32 func_0024DC84(File *, const char *);
s32 func_0024DC9C(File *, const char *);
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void func_00252B8C(void **, const char *);
void func_001E825C(s32, s32, const char *, s32);
}

struct Rep { u32 len, cap; s32 ref; };
struct Alloc { u8 pad[16]; };
struct String { char *p; u8 pad[12]; };
#ifdef VERSION_SCPS_15096
struct Frame { String path, key; Alloc init, alloc; File file; };
#else
struct Frame { String path, key; Alloc init, alloc; String full, prefix; File file; };
#endif

extern "C" {
void func_00627128(String *, const char *, Alloc *);
void func_00626FB0(String *, const String *);
String *func_00627600(String *, const char *, u32);
String *func_00627718(String *, const String *);
void func_00626D48(Rep *, Alloc *);
void func_00627FC0(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
u32 strlen(const char *);
const char *func_00159C20();
extern char D_0072BFB4;
extern u8 D_006354D0;
extern const char *D_006465D8;
extern const char D_006DC658[], D_006DC660[], D_006DC668[], D_006DC670[];
}

static inline const char *c_str(String &s)
{
    s.p[((Rep *)s.p)[-1].len] = D_0072BFB4;
    return s.p;
}

static inline void release(String &s, Alloc &a)
{
    func_00626D48((Rep *)s.p - 1, &a);
    func_00626C70(&a);
    func_00626C68(&s);
}

static inline void discard(String &s, Alloc &a)
{
    Rep *rep = (Rep *)s.p - 1;
    s32 old = rep->ref;
    rep->ref = old - 1;
    if (old <= 0) func_00627FC0(rep, &a);
    func_00626C70(&a);
    func_00626C68(&s);
}

extern "C" void func_001F2138(const char *name)
{
    Frame f;
    void **mgr = func_00252E1C();
    func_0024DA28(&f.file);
    func_00627128(&f.key, D_006DC658, &f.init);
    func_00626FB0(&f.path, &f.key);
    func_00627600(&f.path, name, strlen(name));
    discard(f.key, f.alloc);


    func_00252BC4(mgr, &f.file, c_str(f.path), D_006DC660);
    func_00627128(&f.key, D_006DC668, &f.alloc);
#ifndef VERSION_SCPS_15096
    if (D_006354D0) {
        func_00626FB0(&f.prefix, &f.key);
        func_00627600(&f.prefix, D_006DC670, strlen(D_006DC670));
        const char *suffix = func_00159C20();
        func_00626FB0(&f.full, &f.prefix);
        func_00627600(&f.full, suffix, strlen(suffix));
        func_00627718(&f.key, &f.full);
        release(f.full, f.alloc);
        release(f.prefix, f.alloc);
    }
#endif
    if (func_0024DC84(&f.file, c_str(f.key))) {
        s32 data = func_0024DC84(&f.file, c_str(f.key));
        func_001E825C(data, func_0024DC9C(&f.file, c_str(f.key)), D_006465D8, 2);
    }
    release(f.key, f.alloc);
    release(f.path, f.alloc);
    func_0024DAC0(&f.file);
}
