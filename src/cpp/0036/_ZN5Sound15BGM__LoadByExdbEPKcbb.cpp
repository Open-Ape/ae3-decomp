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
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *s, const String *o) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
String &func_00627718(String *s, const String &o) throw();
String &func_00627600(String *s, const char *str, u32 n) throw();
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
s32 func_004159F8(const char *) throw();
void func_004C59CC(String *a, String *b, s32 c) throw();
void func_004C5AFC(String *a, s32 n) throw();
void func_0024DA28(Iter *it) throw();
void func_0024DAC0(Iter *it) throw();
void *func_00252E1C(void) throw();
s32 func_00252C18(void *mgr) throw();
s32 func_00252B3C(void *mgr, const char *path, s32 a, s32 b) throw();
s32 func_00252B8C(void *mgr, const char *path) throw();
s32 func_00252BC4(void *mgr, Iter *it, const char *name, const char *pat) throw();
void *func_0024DC84(Iter *it, const char *key) throw();
s32 func_0024DC9C(Iter *it, const char *key) throw();
void *func_0036EDAC(s32 size, const char *file, const char *func) throw();
s32 func_00364274(const char *s) throw();
s32 func_003704E8(s32 a) throw();
s32 func_001EF82C(s32 a, const char *s) throw();
void *func_0041B800(s32 size) throw();
void func_0035CAF8(void *p, void *e) throw();
s32 func_001EF4CC(s32 a, void *p) throw();
void func_0035CFD4(s32 a, void *b, void *c, void *d, s32 e, const char *f, bool g) throw();
}

static inline void assign(char &c1, const char &c2) { c1 = c2; }

struct String {
    char *p;
    String()
    {
        Alloc a;
        p = D_00772900.refcopy();
        func_00626C70(&a);
    }
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const { u32 n = size(); assign(p[n], D_0072BFB4); return p; }
    String &operator=(const String &o) { return func_00627718(this, o); }
    String &append(const char *s, u32 n) { return func_00627600(this, s, n); }
    String &append(const char *s) { return append(s, strlen(s)); }
};

inline String operator+(const String &a, const char *b)
{
    String r(a);
    r.append(b);
    return r;
}
extern "C" String func_0049BF08(const String &a, const String &b) throw();
inline String operator+(const String &a, const String &b) { return func_0049BF08(a, b); }

struct Vec {
    String *start, *finish, *eos;
    u32 size() const { return finish - start; }
    String &at(u32 n)
    {
        if (n >= size())
            func_004159F8(D_00714190);
        return start[n];
    }
    ~Vec() { func_004C59CC(start, finish, 0); func_004C5AFC(start, eos - start); }
};
extern "C" Vec func_001F28C4(String s, s32 c) throw();
extern "C" String func_001F2ED0(const String &s) throw();

struct Iter {
    s32 pad;
    Iter() { func_0024DA28(this); }
    ~Iter() { func_0024DAC0(this); }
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
extern "C" Entry *func_001BB508(void *db, Name n) throw();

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
    Entry *e = func_001BB508(D_00697F10->db, Octaword_fromText(name));
    String s20(e->name80);
    s32 r;
    s20 = func_001F2ED0(s20);
    if (!files) {
        s32 s = func_003704E8(func_001EF82C(func_003704E8(D_00697F10->aC), D_00714140));
        void *p = func_0041B800(0x40);
#ifdef VERSION_SCPS_15096
        func_0035CAF8(p, 0);
#else
        func_0035CAF8(p, e);
#endif
        r = func_001EF4CC(s, p);
        func_0035CFD4(func_003704E8(r), 0, bank, ext, extSize, s20.c_str(), loop);
    } else {
        String s40(e->name60);
        s40 = func_001F2ED0(s40);
        String s50(e->name20);
        s50 = func_001F2ED0(s50);
        String s60(name);
        s60 = func_001F2ED0(s60);
        const String s80(D_00714180);
        const String s90 = s80 + D_00714060;
        String s70;
        void *mgr = func_00252E1C();
        Iter it;
        void *data1, *data2;
        s32 size1, size2;
        void *buf1, *buf2;
        void *data3;
        s32 size3;

        s70 = func_001F28C4(s20, '.').at(0);
        func_00252B3C(mgr, (s90 + s20).c_str(), func_00252C18(mgr), 0);
        func_00252BC4(mgr, &it, s80.c_str(), D_00714198);
        data1 = func_0024DC84(&it, s70.c_str());
        size1 = func_0024DC9C(&it, s70.c_str());

        s70 = func_001F28C4(s50, '.').at(0);
        data3 = 0;
        size3 = 0;
        func_00252B3C(mgr, (s90 + s50).c_str(), func_00252C18(mgr), 0);
        func_00252BC4(mgr, &it, s80.c_str(), D_007141A0);
        data2 = func_0024DC84(&it, s70.c_str());
        size2 = func_0024DC9C(&it, s70.c_str());
        buf1 = func_0036EDAC(size1, D_007141A8, D_00714148);
        buf2 = func_0036EDAC(size2, D_007141C0, D_00714148);
        memcpy(buf1, data1, size1);
        memcpy(buf2, data2, size2);
        func_00252B8C(mgr, (s90 + s20).c_str());
        func_00252B8C(mgr, (s90 + s50).c_str());

        s70 = func_001F28C4(s40, '.').at(0);
        if (!func_00364274(s40.c_str())) {
            func_00252B3C(mgr, (s90 + s40).c_str(), func_00252C18(mgr), 0);
            func_00252BC4(mgr, &it, s80.c_str(), D_00714070);
            data3 = func_0024DC84(&it, s70.c_str());
            size3 = func_0024DC9C(&it, s70.c_str());
        }
        {
            s32 s = func_003704E8(func_001EF82C(func_003704E8(D_00697F10->aC), D_00714140));
            void *p = func_0041B800(0x40);
            func_0035CAF8(p, e);
            r = func_001EF4CC(s, p);
            func_0035CFD4(func_003704E8(r), buf2, buf1, data3, size3, s20.c_str(), flag);
        }
        func_00252B8C(mgr, (s90 + s40).c_str());
    }
    return r;
}
