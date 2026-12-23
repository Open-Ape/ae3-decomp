#include "text_command.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x001F03A4, complete-object copy (C1) at 0x001F0430.
// The last member is an empty std::string (GCC 3.2 libstdc++ shape, placeholder names); func_00626C70 = ~allocator.
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep {
    int length;
    int capacity;
    int refcount;
    char *refdata() { return reinterpret_cast<char *>(this + 1); }
    char *refcopy() {
        ++refcount;
        return refdata();
    }
};
static inline Rep &EmptyRep();

extern "C" {
extern Rep D_00772900;
void func_00626C70(Alloc *a);
unsigned long func_003B11D0(s32 r, s32 g, s32 b, s32 a, f32 q);
}

static inline Rep &EmptyRep() { return D_00772900; }

struct String {
    char *p;
    String() {
        Alloc a;
        p = EmptyRep().refcopy();
        func_00626C70(&a);
    }
};

/* TextCommand with its string as a member of a class. */
struct B_001F03A4 {
    s32 type;
    char *letters;
    Color color;
    s32 value;
    String word;
    B_001F03A4(s32);
};

B_001F03A4::B_001F03A4(s32 kind)
{
    type = kind;
    letters = 0;
    color = func_003B11D0(0xFF, 0xFF, 0xFF, 0x80, 1.0f);
    value = 10;
}
