#include "common.h"
#include "mmi.h"

/* matching device: the packed name comparison of mmi.h, with the other half evaluated first. */
static inline int EqualHalf(u128 other, u128 half) {
    int r;
    __asm__("pceqw %0, %1, %2\n\t"
            "ppach %0, $0, %0\n\t"
            "nor %0, $0, %0\n\t"
            "sltiu %0, %0, 1"
            : "=r"(r)
            : "r"(half), "r"(other));
    return r;
}

struct Name {
    union {
        u128 q[2];
        char s[32];
    };
    Name(const char *text) throw();
    bool operator==(const Name &o) const {
        return EqualHalf(o.q[0], q[0]) && EqualHalf(o.q[1], q[1]);
    }
    bool same(const Name &o) const {
        u128 low = q[0];
        /* matching device: load this name's low half before the other one. */
        __asm__("" : "+r"(low));
        return EQ128(low, o.q[0]) && EQ128(q[1], o.q[1]);
    }
};

struct Self {
    u8 pad0[0x38];
    s32 percent;
    s32 pad3C;
    Name name;
};

struct Options;

extern "C" {
extern Options *D_006981A8;
extern const char D_00713F30[], D_00713F38[], D_00713F40[], D_00713F48[], D_00713F50[], D_00713F58[], D_00713F68[];
Name *Octaword_fromText(Name *self, const char *text) throw();
f32 func_00367B10(Options *o, f32 base) throw();
f32 func_00367B80(Options *o, f32 base) throw();
f32 func_00367BF0(Options *o, f32 base) throw();
f32 func_00367C60(Options *o, f32 base) throw();
f32 func_00367CD0(Options *o, f32 base) throw();
f32 func_00367D40(Options *o, f32 base) throw();
f32 func_00367DB0(Options *o, f32 base) throw();
}

inline Name::Name(const char *text) throw() {
    Octaword_fromText(this, text);
}

/* Store the category name and its option volume in percent. */
extern "C" void func_0035EAD0(Self *self, Name name) {
    self->name = name;
    f32 volume = 1.0f;
    if (name == D_00713F30)
        volume = func_00367CD0(D_006981A8, 1.0f);
    else if (name == D_00713F38)
        volume = func_00367B10(D_006981A8, 1.0f);
    else if (name == D_00713F40)
        volume = func_00367B80(D_006981A8, 1.0f);
    else if (name == D_00713F48)
        volume = func_00367BF0(D_006981A8, 1.0f);
    else if (name == D_00713F50)
        volume = func_00367C60(D_006981A8, 1.0f);
    else if (name.same(D_00713F58))
        volume = func_00367D40(D_006981A8, 1.0f);
    else if (name.same(D_00713F68))
        volume = func_00367DB0(D_006981A8, 1.0f);
    /* matching device: keep the name address live past the last comparison. */
    __asm__("" : : "r"(&name));
    volume *= 100.0f;
    self->percent = (s32)volume;
}
