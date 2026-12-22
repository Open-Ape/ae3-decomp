/* Builds the text panel state: empty names, empty lists, the default colors and timings. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the default point (0, 0, 0, 1). */
register Vec unit asm("vf0");

inline void *operator new(unsigned int, void *p) { return p; }

struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
extern "C" void func_00626C70(Alloc *) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

/* The shared empty string of the C++ library: length, capacity and reference count, then the text. */
struct Rep {
    s32 length, capacity, references;
    char *text() { return (char *)(this + 1); }
    char *grab() { ++references; return text(); }
};
extern "C" Rep D_00772900;
struct Holder {
    char *p;
    Holder(char *text, const Alloc &) : p(text) {}
};
struct String {
    Holder holder;
    String(const Alloc &a) : holder(D_00772900.grab(), a) {}
    String() : holder(D_00772900.grab(), Alloc()) {}
};

struct Vector { s32 first, last, limit; };
/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif
/* The style that func_004CA8B0 copies, with the member names of that file. func_001E3F04 sets the three colors. */
struct Style {
    Color field00, field04;
    s32 field08[11];
    Color field34;
    s32 field38[8];
    s32 field58;
    u8 pad5C[0x74];
};
struct Name { s128 lo, hi; };
struct List { void *head; };

struct State {
    s32 f000;
    String f004;
    String f008;
    s32 f00C;
    s32 f010;
    s32 f014;
    u8 pad018[0x4];
    s32 f01C;
    u8 f020;
    u8 f021;
    u8 f022;
    u8 f023;
    u8 f024;
    u8 f025;
    u8 pad026[0x2];
    s32 f028;
    u8 pad02C[0x4];
    s32 f030;
    s32 f034;
    u8 pad038[0x8];
    Vec f040;
    Vec f050;
    s32 f060;
    Vector f064;
    s32 f070;
    s32 f074;
    s32 f078;
    s32 f07C;
    s32 f080;
    s32 f084;
    s32 f088;
    s32 f08C;
    s32 f090;
    s32 f094;
    s32 f098;
    s32 f09C;
#ifndef VERSION_SCPS_15096
    s32 f0A0; /* a vector that is not in the Japanese version */
    s32 f0A4;
    s32 f0A8;
#endif
    s32 f0AC;
    s32 f0B0;
    s32 f0B4;
    s32 f0B8;
    s32 f0BC;
    s32 f0C0;
    s32 f0C4;
    s32 f0C8;
    s32 f0CC;
    s32 f0D0;
    s32 f0D4;
    s32 f0D8;
    f32 f0DC;
#ifndef VERSION_SCPS_15096
    s32 f0E0; /* not in the Japanese version */
#endif
    u8 f0E4;
    u8 pad0E5[0x3];
    s32 f0E8;
    u8 pad0EC[0x4];
    Style f0F0;
    s32 f1C0;
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    s32 f1D8;
    s32 f1DC;
    Vec f1E0;
    u8 pad1F0[0x20];
    Name f210;
    u8 f230;
    u8 f231;
    u8 f232;
    u8 pad233[0x1];
    s32 f234;
    u8 f238;
    u8 f239;
    u8 pad23A[0x2];
    s32 f23C;
    s32 f240;
    s32 f244;
    s32 f248;
    u8 f24C;
    u8 f24D;
    u8 pad24E[0x2];
    s32 f250;
    s32 f254;
    s32 f258;
    u8 pad25C[0x4];
    Vec f260;
    u8 f270;
    u8 pad271[0x3];
    s32 f274;
    s32 f278;
    s32 f27C;
    u8 f280;
    u8 pad281[0x3];
    s32 f284;
    s32 f288;
    s32 f28C;
#ifndef VERSION_SCPS_15096
    s32 f290; /* from here on not in the Japanese version */
    List f294;
    s32 f298;
    u8 pad29C[0x4];
    u8 f2A0;
#endif
};

struct Tag { u8 pad[16]; } __attribute__((aligned(16)));

extern "C" {
extern const char D_006DBBA8[];
s32 func_003705AC();
/* matching device: the definition ignores the second argument, an empty object. */
void func_004CC304(Vector *, const Tag *);
/* matching device: the definition is empty and takes no argument. */
void func_004CC2FC(Tag *);
/* matching device: the definition returns its first argument, unused here. */
void func_004CA8B0(Style *, const Style *);
/* matching device: the definition takes the colors as a plain integer pointer. */
void func_001E3F04(Style *);
/* matching device: the definition is empty and takes no argument. */
void func_001E3A4C(Style *);
void func_0035AB88(Name *, const char *);
/* matching device: the definition ignores the second argument, an empty object. */
void func_004CC5B4(List *, const Tag *);
void func_004CC5F4(List *);
}

extern "C" void func_004CAF28(State *self, s32 owner, const Style *style)
{
    self->f000 = owner;
    Style *own = &self->f0F0;
    new (&self->f004) String;
#ifdef VERSION_SCPS_15096
    new (&self->f008) String;
#else
    List *list;
    {
        Alloc alloc;
        new (&self->f008) String(alloc);
        /* matching device: finish the string before the list address is taken. */
        asm("" : "+r"(self) : "m"(self->f008));
        list = &self->f294;
    }
#endif
    self->f00C = func_003705AC();
    self->f010 = 0;
    self->f014 = 0;
    self->f01C = 0;
    self->f020 = 0;
    self->f021 = 0;
    self->f022 = 0;
    self->f023 = 1;
    self->f024 = 0;
    self->f025 = 1;
    self->f030 = 0;
    self->f034 = 0;
    self->f040 = unit;
    self->f050 = unit;
    self->f060 = 0;
    Tag tag[4];
    func_004CC304(&self->f064, tag);
    func_004CC2FC(tag);
    self->f070 = 0;
    self->f074 = 0;
    self->f078 = 0;
    self->f07C = 0;
    self->f080 = 0;
    self->f084 = 0;
    self->f088 = 0;
    self->f08C = 0;
    self->f090 = 0;
    self->f094 = 0;
    self->f098 = 0;
    self->f09C = 0;
#ifndef VERSION_SCPS_15096
    self->f0A0 = 0;
    self->f0A4 = 0;
    self->f0A8 = 0;
#endif
    self->f0AC = 0;
    self->f0B0 = 0;
    self->f0B4 = 0;
    self->f0B8 = 0;
    self->f0BC = 0;
    self->f0C0 = 0;
    self->f0C4 = 0;
    self->f0C8 = 0;
    self->f0CC = 0;
    self->f0D0 = 0;
    self->f0D4 = 0;
    self->f0D8 = 0;
    self->f0DC = 1.0f;
    self->f0E4 = 0;
    self->f0E8 = 300;
    self->f0F0.field58 = 0;
    func_004CA8B0(own, style);
    func_001E3F04(own);
    func_001E3A4C(own);
    self->f1C0 = 0;
    self->f1C4 = 0;
    self->f1C8 = 0;
    self->f1CC = 0;
    self->f1D0 = 0;
    self->f1D4 = 0;
    self->f1D8 = 0;
    self->f1DC = 0;
    self->f1E0 = unit;
    func_0035AB88(&self->f210, D_006DBBA8);
    self->f230 = 1;
    self->f231 = 0;
    self->f232 = 0;
    self->f234 = 0;
    self->f238 = 0;
    self->f239 = 0;
    self->f23C = 2;
    self->f240 = -1;
    self->f244 = 0;
    self->f248 = 0;
    self->f24C = 0;
    self->f24D = 0;
    self->f250 = 0;
    self->f254 = 0;
    self->f258 = 0;
    self->f270 = 0;
    self->f274 = 0;
    self->f278 = 0;
    self->f27C = 0;
    self->f280 = 0;
    self->f284 = 20;
    self->f288 = 0;
    self->f28C = 255;
#ifndef VERSION_SCPS_15096
    Tag last;
    func_004CC5B4(list, &last);
    self->f298 = 0;
    func_004CC5F4(list);
    self->f290 = 0;
    self->f2A0 = 0;
    self->f0E0 = 0;
#endif
    self->f028 = -1;
    /* matching device: store the vector after the scalar fields. */
    asm("" : : "m"(self->f028));
    self->f260 = unit;
}
