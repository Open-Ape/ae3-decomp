// func_0028AD58 and func_0028AE48: constructor of the scene class whose vtable is at 0x006AF958 (base-object and
// complete-object copies). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
#include "name_entry_panel.h"

extern "C" {
extern const char D_00691FC0[]; // " "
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

/* The panel of name_entry_panel.h with its base class and the classes of its members. */
struct C_006AF958 : C_006AF408 {
    s32 side;
#ifndef VERSION_SCPS_15096
    /* These four members are not in the Japanese version. */
    s32 lineLength;
    f32 offset;
    u8 pad244[0xC];
    u128 letterSize;
    f32 pitch;
#endif
    s32 banks[2];
    s32 loaded0, loaded1;
    s32 dirty[5];
    s32 layouts[5];
    s32 fade;
    u8 pad2A0[0xBC];
    s32 mode;
    s32 cursor;
#ifndef VERSION_SCPS_15096
    u8 pad364[0xC];
    u128 markPlace; /* not in the Japanese version */
#endif
    B_00256CF8 keys;
    s32 tap;
    s32 lastX, lastY;
    u8 pad3A8[8];
    bool joined; /* the first byte of the text */
    u8 pad3B1[NAME_SLOTS * 8 - 1];
    char text[NAME_SLOTS][8];
    Pair label;
    u8 pad6B8[4];
    C_006AF3C8 choice __attribute__((aligned(16))); /* the start of a menu object, which holds vectors */
    C_006AF958();
    virtual void key();
    virtual ~C_006AF958() throw();
};

C_006AF958::C_006AF958()
{
    joined = false;
    for (s32 i = 0; i < NAME_SLOTS; i++) {
        strcpy(text[i], D_00691FC0);
    }
    for (s32 i = 0; i < 5; i++) {
        dirty[i] = 0;
        layouts[i] = 0;
    }
    fade = 0;
#ifdef VERSION_SCPS_15096
    mode = 0; /* the later versions choose the first page of letters by the language, in func_0028B560 */
#endif
    cursor = 0;
    ::func_00256DA4(&keys, 3, 4, 0, 0);
    tap = 0;
    lastX = -1;
    loaded0 = 0x22;
    lastY = -1;
    loaded1 = 0x22;
}
