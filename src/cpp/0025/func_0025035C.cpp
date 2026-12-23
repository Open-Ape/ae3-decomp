// Static archive (func_0049A688 ctor) opens PREFIX + path (path relative to *self unless it starts with /),
// returns whether the file handle query succeeds (COW std::string temporaries written as explicit libstdc++ calls).
#include "common.h"

extern "C" u32 strlen(const char *) throw();

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Info { s32 pad[16]; };
struct Archive { s32 pad; };

extern "C" {
void func_0049A688(Archive *a) throw();
void func_00627128(String *s, const char *str, Alloc *a) throw();
String *func_00627248(String *s, const char *str, u32 n) throw();
void func_00627550(String *s, const String *o) throw();
void func_00627600(String *s, const char *str, u32 n) throw();
String *func_00627718(String *s, const String *o) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
void func_00252924(String *s) throw();
s32 func_001DA940(Archive *a, s32 *h, const char *name, Info *info) throw();
s32 func_001DA880(Archive *a, s32 h, s32 m, s32 n) throw();
s32 func_001DB6A4(Archive *a, s32 h, s32 *out) throw();
s32 func_001DB798(Archive *a, s32 h) throw();
extern s8 D_0072C7A0;
extern Archive D_00771798;
extern Rep D_00772900;
extern u8 D_0072BFB4;
extern const char D_006493C8[];
extern const char D_006EB1D8[];
}

static inline s32 openf(Archive *ar, s32 &h, const char *n, Info &i) { return func_001DA940(ar, &h, n, &i); }
static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

static inline Archive *getArchive()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

#ifdef VERSION_SCPS_15096
extern "C" void func_0049BF08(String *sum, const String *a, const String *b);
#endif
extern "C" s32 func_0025035C(const String *self, const char *path)
{
    Archive *ar = getArchive();
    String s;
    Alloc a;
    String t;
    String full;
    s32 h;
    s32 res;
    Info info;
    D_00772900.ref++;
    s.p = (char *)(&D_00772900 + 1);
    func_00626C70(&a);
    if (*path == '/') {
        func_00627248(&s, path + 1, strlen(path + 1));
    } else {
        func_00626FB0(&full, self);
        func_00627600(&full, D_006EB1D8, strlen(D_006EB1D8));
        func_00626FB0(&t, &full);
        func_00627600(&t, path, strlen(path));
        func_00627718(&s, &t);
        destroy(&t, &a);
        destroy(&full, &a);
    }
#ifdef VERSION_SCPS_15096
    func_00627128(&t, D_006493C8, &a);
    func_0049BF08(&full, &t, &s);
    openf(ar, h, c_str(&full), info);
    Alloc b;
    destroy(&full, &b);
    destroy(&t, &b);
#else
    func_00627128(&full, D_006493C8, &a);
    func_00627550(&full, &s);
    func_00252924(&full);
    openf(ar, h, c_str(&full), info);
#endif
    if (func_001DA880(ar, h, 1, 0) == 1) {
        func_001DB6A4(ar, h, &res);
        func_001DB798(ar, h);
        s32 r = res >= 0;
#ifdef VERSION_SCPS_15096
        destroy(&s, &b);
        return r;
#else
        destroy(&full, &a);
        destroy(&s, &a);
        return r;
#endif
    }
#ifdef VERSION_SCPS_15096
    destroy(&s, &b);
    return 0;
#else
    destroy(&full, &a);
    destroy(&s, &a);
    return 0;
#endif
}
