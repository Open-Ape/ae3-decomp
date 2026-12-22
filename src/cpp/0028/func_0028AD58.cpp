// func_0028AD58 and func_0028AE48: constructor of the scene class whose vtable is at 0x006AF958 (base-object and
// complete-object copies). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" {
extern const char D_00691FC0[]; // ""
extern char *strcpy(char *, const char *);
}

struct B_0025B844 { virtual void key(); virtual ~B_0025B844() throw(); };
struct C_006AF408 : B_0025B844 {
    C_006AF408() throw();
    virtual void key();
    virtual ~C_006AF408() throw();
    u8 pad004[0x234];
};
struct B_00256CF8 {
    void *owned_buffer;
    B_00256CF8() throw();
    virtual void key();
    virtual ~B_00256CF8() throw();
    u8 pad008[0x14];
};
struct C_006AF3C8 {
    C_006AF3C8() throw();
    virtual ~C_006AF3C8() throw();
};
struct Pair {
    s32 a, b;
    Pair() : a(0), b(0) {}
};

extern "C" void func_00256DA4(B_00256CF8 *, s32, s32, s32, s32) throw();

/* The number of characters the panel has room for. */
#ifdef VERSION_SCPS_15096
enum { NAME_SLOTS = 32 };
#else
enum { NAME_SLOTS = 48 };
#endif

struct C_006AF958 : C_006AF408 {
    s32 side;
#ifndef VERSION_SCPS_15096
    /* These four members are not in the Japanese version. */
    s32 height;
    f32 offset;
    u8 pad244[0xC];
    u128 color;
    f32 pitch;
#endif
    s32 banks[2];
    s32 f26C;
    s32 f270;
    s32 f274[5];
    s32 f288[5];
    s32 f29C;
    u8 pad2A0[0xBC];
    s32 mode;
    s32 f360;
#ifndef VERSION_SCPS_15096
    u8 pad364[0xC];
    u128 mark; /* not in the Japanese version */
#endif
    B_00256CF8 f380;
    s32 f39C;
    s32 f3A0;
    s32 f3A4;
    u8 pad3A8[8];
    bool f3B0;
    u8 pad3B1[NAME_SLOTS * 8 - 1];
    char names[NAME_SLOTS][8];
    Pair f6B0;
    u8 pad6B8[4];
    C_006AF3C8 f6C0 __attribute__((aligned(16))); /* the start of a menu object, which holds vectors */
    C_006AF958();
    virtual void key();
    virtual ~C_006AF958() throw();
};

C_006AF958::C_006AF958()
{
    f3B0 = false;
    for (s32 i = 0; i < NAME_SLOTS; i++) {
        strcpy(names[i], D_00691FC0);
    }
    for (s32 i = 0; i < 5; i++) {
        f274[i] = 0;
        f288[i] = 0;
    }
    f29C = 0;
#ifdef VERSION_SCPS_15096
    mode = 0; /* the later versions choose the first page of letters by the language, in func_0028B560 */
#endif
    f360 = 0;
    ::func_00256DA4(&f380, 3, 4, 0, 0);
    f39C = 0;
    f3A0 = -1;
    f26C = 0x22;
    f3A4 = -1;
    f270 = 0x22;
}
