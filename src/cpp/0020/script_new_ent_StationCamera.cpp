#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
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
f32 script_getNumber(void *, int, const char *, f32);
void StationCameraEntitySettings_construct(void *);
void *StationCameraEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0D60[];
extern char D_006E0D68[];
extern char D_006E0D78[];
extern char D_006E0D18[];
extern char D_006E0D28[];
extern char D_006E0D80[];
extern char D_006E0D90[];
extern char D_006E0DA0[];
extern char D_006E0DB0[];
extern char D_006E0DC0[];
extern char D_006E0DD0[];
extern char D_006E0DE0[];
extern char D_006E0DF0[];
extern char D_006E0E00[];
extern char D_006E0E10[];
extern char D_006E0E20[];
extern char D_006E0E30[];
extern char D_006E0E40[];
extern char D_006E0E50[];
extern char D_006E0E60[];
extern char D_006E0E70[];
extern char D_006E0E80[];
extern char D_006E0E90[];
extern char D_006E0EA0[];
extern char D_006E0EB0[];
extern char D_006E0EC0[];
extern char D_006E0ED0[];
extern char D_006E0EE0[];
extern char D_006E0EF0[];
extern char D_006E0F00[];
extern char D_006E0F10[];
extern char D_006E0F20[];
extern char D_006E0F30[];
extern char D_006E0F40[];
extern char D_006E0F50[];
extern char D_006E0F60[];
extern char D_006E0F70[];

void script_new_ent_StationCamera(void *state) {
    u8 data[0x210];

    StationCameraEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    FIELD(f32, 0x60) = script_getNumber(state, 2, D_006E0D60, FIELD(f32, 0x60));
    FIELD(f32, 0x64) = script_getNumber(state, 2, D_006E0D68, FIELD(f32, 0x64));
    FIELD(f32, 0x68) = script_getNumber(state, 2, D_006E0D78, FIELD(f32, 0x68));
    FIELD(f32, 0x200) = script_getNumber(state, 2, D_006E0D18, FIELD(f32, 0x200));
    FIELD(f32, 0x204) = script_getNumber(state, 2, D_006E0D28, FIELD(f32, 0x204));
    FIELD(f32, 0x6c) = script_getNumber(state, 2, D_006E0D80, FIELD(f32, 0x6c));
    FIELD(f32, 0x70) = script_getNumber(state, 2, D_006E0D90, FIELD(f32, 0x70));
    FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E0DA0, FIELD(Key, 0x80));
    FIELD(f32, 0xa0) = script_getNumber(state, 2, D_006E0DB0, FIELD(f32, 0xa0));
    FIELD(f32, 0xa4) = script_getNumber(state, 2, D_006E0DC0, FIELD(f32, 0xa4));
    FIELD(f32, 0xa8) = script_getNumber(state, 2, D_006E0DD0, FIELD(f32, 0xa8));
    FIELD(Key, 0xb0) = script_getNameOr(state, 2, D_006E0DE0, FIELD(Key, 0xb0));
    FIELD(f32, 0xd0) = script_getNumber(state, 2, D_006E0DF0, FIELD(f32, 0xd0));
    FIELD(f32, 0xd4) = script_getNumber(state, 2, D_006E0E00, FIELD(f32, 0xd4));
    FIELD(f32, 0xd8) = script_getNumber(state, 2, D_006E0E10, FIELD(f32, 0xd8));
    FIELD(Key, 0xe0) = script_getNameOr(state, 2, D_006E0E20, FIELD(Key, 0xe0));
    FIELD(f32, 0x100) = script_getNumber(state, 2, D_006E0E30, FIELD(f32, 0x100));
    FIELD(f32, 0x104) = script_getNumber(state, 2, D_006E0E40, FIELD(f32, 0x104));
    FIELD(f32, 0x108) = script_getNumber(state, 2, D_006E0E50, FIELD(f32, 0x108));
    FIELD(Key, 0x110) = script_getNameOr(state, 2, D_006E0E60, FIELD(Key, 0x110));
    FIELD(f32, 0x130) = script_getNumber(state, 2, D_006E0E70, FIELD(f32, 0x130));
    FIELD(f32, 0x134) = script_getNumber(state, 2, D_006E0E80, FIELD(f32, 0x134));
    FIELD(f32, 0x138) = script_getNumber(state, 2, D_006E0E90, FIELD(f32, 0x138));
    FIELD(Key, 0x140) = script_getNameOr(state, 2, D_006E0EA0, FIELD(Key, 0x140));
    FIELD(f32, 0x160) = script_getNumber(state, 2, D_006E0EB0, FIELD(f32, 0x160));
    FIELD(f32, 0x164) = script_getNumber(state, 2, D_006E0EC0, FIELD(f32, 0x164));
    FIELD(f32, 0x168) = script_getNumber(state, 2, D_006E0ED0, FIELD(f32, 0x168));
    FIELD(Key, 0x170) = script_getNameOr(state, 2, D_006E0EE0, FIELD(Key, 0x170));
    FIELD(f32, 0x190) = script_getNumber(state, 2, D_006E0EF0, FIELD(f32, 0x190));
    FIELD(f32, 0x194) = script_getNumber(state, 2, D_006E0F00, FIELD(f32, 0x194));
    FIELD(f32, 0x198) = script_getNumber(state, 2, D_006E0F10, FIELD(f32, 0x198));
    FIELD(Key, 0x1a0) = script_getNameOr(state, 2, D_006E0F20, FIELD(Key, 0x1a0));
    FIELD(f32, 0x1c0) = script_getNumber(state, 2, D_006E0F30, FIELD(f32, 0x1c0));
    FIELD(f32, 0x1c4) = script_getNumber(state, 2, D_006E0F40, FIELD(f32, 0x1c4));
    FIELD(f32, 0x1c8) = script_getNumber(state, 2, D_006E0F50, FIELD(f32, 0x1c8));
    FIELD(Key, 0x1d0) = script_getNameOr(state, 2, D_006E0F60, FIELD(Key, 0x1d0));
    FIELD(f32, 0x1f0) = script_getNumber(state, 2, D_006E0F70, FIELD(f32, 0x1f0));
    StationCameraEntity_create(data);
}
}
