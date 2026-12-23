// func_0036356C: loads the sound group of one of eight kinds ("p_1" .. "p_11"). When the group changed, its effects are
// activated and, unless told not to, its music file is started from /sound/bgm: the path of the group's entry
// without its last three characters. Names are inferred.
#include "common.h"

/* The allocator lifetime and string layout follow func_0036590C. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Manager;
struct Bank;
struct Name { u128 a, b; };
struct Info { u8 pad[0x60]; char name[1]; };
struct InputIteratorTag {};

extern "C" {
u32 strlen(const char *) throw();
s32 memcmp(const void *, const void *, u32) throw();
void func_00627128(String *, const char *, const Alloc *) throw();
String &func_00627248(String *, const char *, u32) throw();
String &func_00627718(String *, const String &) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
void func_00626EF0(String *) throw();
String &func_00509B70(String *, char *, char *, const char *, const char *, InputIteratorTag) throw();
void func_00255B34(void) throw();
void *func_0041B800(s32) throw();
s32 func_00361AD4(Manager *) throw();
s32 func_0035FE34(Manager *) throw();
void func_0036352C(void) throw();
void func_003639AC(void) throw();
Name Octaword_fromText(const char *) throw();
Info *func_0035FB08(Manager *, const Name &) throw();
Bank *func_0035FAF8(Manager *) throw();
Info *func_001BB508(Bank *, const Name &) throw();
void func_003641C8(const char *) throw();
void func_003628C8(void) throw();
void func_003628D8(void) throw();
s32 func_00362A4C(const char *, bool) throw();
void func_0036590C(const char *) throw();
s32 func_0036A098(s32, const char *, s32, const char *, const char *, s32) throw();

extern const char D_0072BFB4;               // the string's terminating zero
/* matching device: a weak declaration keeps the load of the manager in a branch-likely delay slot, as in
   func_00362A4C. */
extern Manager *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 D_00697F3C;
extern bool D_00697F96;
extern s32 D_006981D8;
extern s32 D_00744CD8;
extern const char D_00714180[];             // "/sound/bgm"
extern const char D_00714510[];             // "p_2"
extern const char D_00714518[];             // "p_1"
extern const char D_00714520[];             // "bgm"
extern const char D_00714528[];             // "p_7"
extern const char D_00714530[];             // "p_8"
extern const char D_00714538[];             // "p_9"
extern const char D_00714540[];             // "p_10"
extern const char D_00714548[];             // "p_11"
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
    String &operator=(const char *s) { return func_00627248(this, s, strlen(s)); }
    String &operator=(const String &s) { return func_00627718(this, s); }
    s32 compare(const String &str) const
    {
        u32 size = this->size();
        u32 osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
    void leak() { if (rep()->ref >= 0) func_00626EF0(this); }
    char *end() { leak(); return p + size(); }
    void erase(char *pos)
    {
        func_00509B70(this, pos, pos + 1, p, p, InputIteratorTag());
        rep()->ref = -1;
    }
} __attribute__((aligned(16)));

static inline bool operator!=(const String &a, const String &b) { return a.compare(b) != 0; }

extern "C" String D_00744CE8;               // name of the loaded group

static inline Manager *getManager()
{
    if (D_006B3EB0 == 0) {
        Manager *m = (Manager *)func_0041B800(0x34);
        func_00361AD4(m);
        D_006B3EB0 = m;
    }
    if (D_00697F10 == 0) {
        func_0035FE34(D_006B3EB0);
    }
    return D_006B3EB0;
}

extern "C" void func_0036356C(s32 kind, bool silent)
{
    func_0036352C();
    func_003639AC();
    String name(D_00714510);
    switch (kind) {
    case 1: name = D_00714518; break;
    case 2: name = D_00714528; break;
    case 3: name = D_00714530; break;
    case 0:
    case 4: name = D_00714510; break;
    case 5: name = D_00714538; break;
    case 6: name = D_00714540; break;
    case 7: name = D_00714548; break;
    }
    bool changed = name != D_00744CE8;
    if (changed) func_00255B34();
    func_003641C8(func_0035FB08(getManager(), Octaword_fromText(name.c_str()))->name);
    func_003628C8();
    D_00744CD8 = func_00362A4C(name.c_str(), changed);
    func_003628D8();
    if (changed) {
        func_0036590C(name.c_str());
        if (!silent) {
            Bank *bank = func_0035FAF8(getManager());
            String path(func_001BB508(bank, Octaword_fromText(name.c_str()))->name);
            for (s32 i = 0; i < 3; i++) path.erase(path.end() - 1);
            func_0036A098(D_006981D8, path.c_str(), D_00697F3C, D_00714180, D_00714520, 0);
        }
    }
    D_00744CE8 = name;
    D_00697F96 = true;
}
