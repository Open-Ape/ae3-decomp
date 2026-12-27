// FontFiles_construct: constructor of an object holding seven std::string members and a std::map at +0x30.
// The first string gets a region-dependent name (language_current), a few events are posted through letterMetrics_setDefault,
// the third string copies the first, four counters are cleared and the map is emptied.
#include "common.h"

struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refcopy() { ref++; return (char *)(this + 1); } };
struct String;
struct Tree;
struct TreeAlloc { TreeAlloc() throw() {} } __attribute__((aligned(16)));
struct Msg {
    s32 a, b, c, d, val, f;
    Msg(s32 v) { a = 0; b = 0; c = 0; d = 0; val = v; f = 0; }
};

extern "C" {
extern Rep D_00772900;
extern s32 language_current;
extern char D_006DBEC8[];
extern char D_006DBEE8[];
extern char D_006DBF00[];
extern char D_006DBF18[];
extern char D_006DBF30[];
void allocator_destruct_Char(Alloc *a) throw();
u32 strlen(const char *s) throw();
String *string_assignCharsN(String *s, const char *str, u32 n) throw();
s32 string_compareCString(const String *s, const char *str) throw();
String *string_assign(String *a, const String &b) throw();
void LetterOffsetMap_construct(Tree *t, const TreeAlloc &a) throw();
void LetterOffsetMap_makeEmpty(Tree *t) throw();
void LetterOffsetMap_clear(Tree *t) throw();
s32 letterMetrics_setDefault(s32 id, Msg *m) throw();
}
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct String {
    char *p;
    void init() { Alloc a; p = D_00772900.refcopy(); }
    String &assign(const char *s, u32 n) { string_assignCharsN(this, s, n); return *this; }
    String &operator=(const char *s) { return assign(s, strlen(s)); }
    String &operator=(const String &o) { string_assign(this, o); return *this; }
    s32 compare(const char *s) const { return string_compareCString(this, s); }
};
inline bool operator==(const String &a, const char *b) { return a.compare(b) == 0; }

struct Tree {
    void *header;
    u32 count;
    s32 cmp;
    void clear() { LetterOffsetMap_clear(this); }
};

#ifdef VERSION_SCPS_15096
// The Japanese version has three strings, one name for every language and no events; the map is at +0x20.
extern "C" char D_006DBD90[];

struct Obj {
    String s0, s1, s2;
    s32 pad;
    s32 a, b, c, d;
    Tree map;
};

/* Chooses the font files for the language, among them two for Korean, and enters default widths for some special
 * letters. */
extern "C" void FontFiles_construct(Obj *self)
{
    self->s0.init();
    self->s1.init();
    self->s2.init();
    {
        TreeAlloc ta;
        LetterOffsetMap_construct(&self->map, ta);
    }
    self->map.count = 0;
    LetterOffsetMap_makeEmpty(&self->map);

    self->s0 = D_006DBD90;
    self->s2 = self->s0;
    self->d = 0;
    self->c = 0;
    self->b = 0;
    self->a = 0;
    self->map.clear();
}
#else
struct Obj {
    String s0, s1, s2, s3, s4, s5, s6;
    s32 pad;
    s32 a, b, c, d;
    Tree map;
};

/* Chooses the font files for the language, among them two for Korean, and enters default widths for some special
 * letters. */
extern "C" void FontFiles_construct(Obj *self)
{
    String *s5 = &self->s5;

    self->s0.init();
    self->s1.init();
    self->s2.init();
    self->s3.init();
    self->s4.init();
    self->s5.init();
    self->s6.init();
    {
        TreeAlloc ta;
        LetterOffsetMap_construct(&self->map, ta);
    }
    self->map.count = 0;
    LetterOffsetMap_makeEmpty(&self->map);

    if (language_current == 0xE) {
        self->s0 = D_006DBEC8;
    } else {
        switch (language_current) {
        case 2:
            *s5 = D_006DBF30;
            self->s0 = D_006DBF00;
            break;
        case 3:
            *s5 = D_006DBF30;
            self->s0 = D_006DBF00;
            break;
        default:
            *s5 = D_006DBF30;
            self->s0 = D_006DBEE8;
            break;
        }
    }
    if (self->s0 == D_006DBEE8) {
        Msg m(0x3D4);
        letterMetrics_setDefault(0x135, &m);
        letterMetrics_setDefault(0x136, &m);
        m.val = 0x7D0;
        letterMetrics_setDefault(0xBA, &m);
    } else if (self->s0 == D_006DBF00) {
        Msg m(0x7D0);
        letterMetrics_setDefault(0xBA, &m);
    }
    if (language_current == 0xE) {
        self->s6 = D_006DBF18;
        *s5 = D_006DBF30;
    }
    Msg m(0x41A);
    letterMetrics_setDefault(0x25E8, &m);
    self->s2 = self->s0;
    self->d = 0;
    self->c = 0;
    self->b = 0;
    self->a = 0;
    self->map.clear();
}
#endif
