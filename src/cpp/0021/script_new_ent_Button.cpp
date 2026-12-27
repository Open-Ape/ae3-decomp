#include "common.h"

struct Key;
extern "C" void Octaword_fromText(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { Octaword_fromText(this, name); }
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
extern char D_006E0F90[], D_006E1D78[];
void ButtonEntitySettings_construct(void *);
void *ButtonEntity_create(void *);
extern char D_006E1D60[];
extern char D_006E1D68[];
extern char D_006E1CF0[];
extern char D_006E18D0[];
extern char D_006E1D00[];
extern char D_006E0AD0[];
extern char D_006E12F0[];
extern char D_006E0AF0[];
extern char D_006E1C50[];
extern char D_006E18B0[];
extern char D_006E18C0[];
extern char D_006E1040[];
extern char D_006E1A28[];
extern char D_006E1A38[];
extern char D_006E1D88[];
extern char D_006E1C88[];

void script_new_ent_Button(void *state, const char *first, const char *second, const char *third) {
    u8 data[0x1f0];

    ButtonEntitySettings_construct(data);
    FIELD(Key, 0x20) = Key(first);
    FIELD(Key, 0x40) = Key(second);
    FIELD(Key, 0x60) = Key(third);
    FIELD(Key, 0x80) = script_getName(state, 2, D_006E1D60, 0);
    FIELD(Key, 0xa0) = script_getName(state, 2, D_006E1D68, 0);
    u8 a = script_getFlag(state, 2, D_006E0F90, 0);
    u8 b = script_getFlag(state, 2, D_006E1D78, 0);
    FIELD(u8, 0xc0) = a || b;
    FIELD(f32, 0xc4) = script_getNumber(state, 2, D_006E1CF0, 0.1f);
    FIELD(u8, 0xc8) = script_getFlag(state, 2, D_006E18D0, 0);
    FIELD(Key, 0xd0) = script_getName(state, 2, D_006E1D00, 0);
    FIELD(Key, 0xf0) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0x110) = script_getName(state, 2, D_006E12F0, 0);
    FIELD(f32, 0x130) = script_getNumber(state, 2, D_006E0AF0, FIELD(f32, 0x130));
    FIELD(u8, 0x134) = script_getFlag(state, 2, D_006E1C50, 0);
    FIELD(u8, 0x135) = script_getFlag(state, 2, D_006E18B0, 0);
    FIELD(u8, 0x1b0) = script_getFlag(state, 2, D_006E18C0, 0);
    FIELD(Key, 0x140) = script_getName(state, 2, D_006E1040, 0);
    FIELD(Key, 0x170) = script_getNameOr(state, 2, D_006E1A28, FIELD(Key, 0x170));
    FIELD(Key, 0x190) = script_getNameOr(state, 2, D_006E1A38, FIELD(Key, 0x190));
    FIELD(u8, 0x1e0) = script_getFlag(state, 2, D_006E1D88, FIELD(u8, 0x1e0));
    FIELD(u8, 0x1e1) = script_getFlag(state, 2, D_006E1C88, FIELD(u8, 0x1e1));
    ButtonEntity_create(data);
}
}
