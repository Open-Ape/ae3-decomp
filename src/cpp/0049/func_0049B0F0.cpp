// func_0049B0F0: joins up to four strings into a std::ostringstream (each followed by the same stream
// manipulator), then hands the result's length and c_str() to one of three back ends picked by D_0063547C /
// D_00635474. GCC 3.2 libstdc++ shape: func_00626758 / func_006268B8 = ostringstream ctor / dtor,
// func_00623FE0 = stringbuf::str(), c_str() writes _Rep::_S_terminal (D_0072BFB4) at data()[size()],
// func_00626D48 = _Rep::_M_dispose, func_00626C70 = ~allocator, func_00626C68 = ~_Alloc_hider.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 len, cap, ref; };
struct String;
struct OStream;
struct StringBuf;

extern "C" {
extern char D_0072BFB4;
extern s32 D_0063547C;
extern s32 D_00635474;
extern char D_006CD2D0[];
extern char D_006CD218[];
extern char D_006CD240[];
void func_00626758(OStream *os, s32 mode) throw();
void func_006268B8(OStream *os) throw();
OStream *func_006265B0(OStream *os, const char *s) throw();
OStream *func_00626178(OStream *os, OStream *(*pf)(OStream *)) throw();
OStream *func_00626598(OStream *os) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
s32 func_0049B2FC(void *obj, s32 len, const char *p) throw();
s32 func_001D9CBC(void *obj, s32 len, const char *p) throw();
s32 func_0042BDA0(char *buf, s32 size, const char *fmt, const char *a, const char *b, void *obj) throw();
s32 sceSifLoadModule(char *buf, s32 len, const char *p) throw();
}

struct String {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    u32 size() const { return rep()->len; }
    const char *c_str()
    {
        u32 n = size();
        p[n] = D_0072BFB4;
        return p;
    }
    ~String()
    {
        Alloc a;
        func_00626D48(rep(), &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

extern "C" String func_00623FE0(const StringBuf *sb) throw();

struct StringBuf { char pad[0x4C]; };

struct OStream {
    void *vptr;
    StringBuf sb;
    char rest[0x12C - 0x50];
    OStream(s32 mode) { func_00626758(this, mode); }
    ~OStream() { func_006268B8(this); }
    String str() const { return func_00623FE0(&sb); }
    OStream &operator<<(const char *s) { return *func_006265B0(this, s); }
    OStream &operator<<(OStream *(*pf)(OStream *)) { return *func_00626178(this, pf); }
} __attribute__((aligned(16)));

extern "C" s32 func_0049B0F0(void *obj, const char *a, const char *b, const char *c, const char *d)
{
    const char *p = 0;
    s32 len = 0;
    s32 r;
    OStream os(0x10);

    if (a) {
        os << a << func_00626598;
        if (b) {
            os << b << func_00626598;
            if (c) {
                os << c << func_00626598;
                if (d) {
                    os << d << func_00626598;
                }
            }
        }
        len = os.str().size();
        p = os.str().c_str();
    }
    if (D_0063547C == 2) goto first;
    if (D_0063547C == 3) {
    first:
        r = func_0049B2FC(obj, len, p);
    } else if (D_00635474 == 2) {
        r = func_001D9CBC(obj, len, p);
    } else {
        char buf[0x400];
        func_0042BDA0(buf, 0x400, D_006CD2D0, D_006CD218, D_006CD240, obj);
        r = sceSifLoadModule(buf, len, p);
    }
    return r;
}
