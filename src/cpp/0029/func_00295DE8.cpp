// Constructor of a named model part (vtable D_006AFF68) on the base built by func_0052A338: copies its label,
// takes the packed name of entry `index` from the owner and, when that name ends in ".x", replaces it by the name
// without the suffix. Retail keeps both constructor copies: the base-object one (C2) at 0x00295DE8 and the
// complete-object one (C1) at 0x00295F1C.
// Needed for the match: the suffix test as an inline bool function; f144 cleared after the name is replaced.
#include "common.h"
struct Name {
    u128 a, b;
};
struct Part {
    s32 f0;
    void *handle;
};
struct Owner {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual const Name *NameOf(s32 index);
    u8 pad04[0x110];
    Part *part;
};
extern "C" {
char *strcpy(char *, const char *);
u32 strlen(const char *);
Name Octaword_fromText(const char *) throw();
void func_002A81D4(void *, s32);
}
struct B_0052A338 {
    B_0052A338(Owner *owner, s32 a, s32 b, s32 index);
    virtual void key();
    u8 pad04[0x14];
};
static inline bool IsExternal(const char *s)
{
    const char *end = s + strlen(s);
    return end[-2] == '.' && end[-1] == 'x';
}
struct C_006AFF60 : B_0052A338 {
    char label[0x128];
    s32 f140;
    s32 f144;
    s32 f148;
    u8 pad14C[4];
    s32 f150;
    s32 f154;
    u8 pad158[8];
    Name name;
    C_006AFF60(const char *text, s32 a, s32 b, s32 index, Owner *owner);
    virtual void key();
};

C_006AFF60::C_006AFF60(const char *text, s32 a, s32 b, s32 index, Owner *owner)
    : B_0052A338(owner, a, b, index), f140(0), f148(0), f150(0)
{
    strcpy(label, text);
    name = *owner->NameOf(index);
    if (IsExternal((char *)&name)) {
        char buf[0x40];
        strcpy(buf, (char *)&name);
        buf[strlen((char *)&name) - 2] = 0;
        name = Octaword_fromText(buf);
        f144 = 0;
    } else {
        f144 = 1;
    }
    f154 = -1;
    func_002A81D4(owner->part->handle, 0);
}
