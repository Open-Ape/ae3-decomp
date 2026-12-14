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
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_004E0690(void *);
void *func_00383338(void *);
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

void func_0020E958(void *state) {
    u8 data[0x210];

    func_004E0690(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AC0, 0);
    FIELD(f32, 0x60) = func_0020D9C8(state, 2, D_006E0D60, FIELD(f32, 0x60));
    FIELD(f32, 0x64) = func_0020D9C8(state, 2, D_006E0D68, FIELD(f32, 0x64));
    FIELD(f32, 0x68) = func_0020D9C8(state, 2, D_006E0D78, FIELD(f32, 0x68));
    FIELD(f32, 0x200) = func_0020D9C8(state, 2, D_006E0D18, FIELD(f32, 0x200));
    FIELD(f32, 0x204) = func_0020D9C8(state, 2, D_006E0D28, FIELD(f32, 0x204));
    FIELD(f32, 0x6c) = func_0020D9C8(state, 2, D_006E0D80, FIELD(f32, 0x6c));
    FIELD(f32, 0x70) = func_0020D9C8(state, 2, D_006E0D90, FIELD(f32, 0x70));
    FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E0DA0, FIELD(Key, 0x80));
    FIELD(f32, 0xa0) = func_0020D9C8(state, 2, D_006E0DB0, FIELD(f32, 0xa0));
    FIELD(f32, 0xa4) = func_0020D9C8(state, 2, D_006E0DC0, FIELD(f32, 0xa4));
    FIELD(f32, 0xa8) = func_0020D9C8(state, 2, D_006E0DD0, FIELD(f32, 0xa8));
    FIELD(Key, 0xb0) = func_0020D7F4(state, 2, D_006E0DE0, FIELD(Key, 0xb0));
    FIELD(f32, 0xd0) = func_0020D9C8(state, 2, D_006E0DF0, FIELD(f32, 0xd0));
    FIELD(f32, 0xd4) = func_0020D9C8(state, 2, D_006E0E00, FIELD(f32, 0xd4));
    FIELD(f32, 0xd8) = func_0020D9C8(state, 2, D_006E0E10, FIELD(f32, 0xd8));
    FIELD(Key, 0xe0) = func_0020D7F4(state, 2, D_006E0E20, FIELD(Key, 0xe0));
    FIELD(f32, 0x100) = func_0020D9C8(state, 2, D_006E0E30, FIELD(f32, 0x100));
    FIELD(f32, 0x104) = func_0020D9C8(state, 2, D_006E0E40, FIELD(f32, 0x104));
    FIELD(f32, 0x108) = func_0020D9C8(state, 2, D_006E0E50, FIELD(f32, 0x108));
    FIELD(Key, 0x110) = func_0020D7F4(state, 2, D_006E0E60, FIELD(Key, 0x110));
    FIELD(f32, 0x130) = func_0020D9C8(state, 2, D_006E0E70, FIELD(f32, 0x130));
    FIELD(f32, 0x134) = func_0020D9C8(state, 2, D_006E0E80, FIELD(f32, 0x134));
    FIELD(f32, 0x138) = func_0020D9C8(state, 2, D_006E0E90, FIELD(f32, 0x138));
    FIELD(Key, 0x140) = func_0020D7F4(state, 2, D_006E0EA0, FIELD(Key, 0x140));
    FIELD(f32, 0x160) = func_0020D9C8(state, 2, D_006E0EB0, FIELD(f32, 0x160));
    FIELD(f32, 0x164) = func_0020D9C8(state, 2, D_006E0EC0, FIELD(f32, 0x164));
    FIELD(f32, 0x168) = func_0020D9C8(state, 2, D_006E0ED0, FIELD(f32, 0x168));
    FIELD(Key, 0x170) = func_0020D7F4(state, 2, D_006E0EE0, FIELD(Key, 0x170));
    FIELD(f32, 0x190) = func_0020D9C8(state, 2, D_006E0EF0, FIELD(f32, 0x190));
    FIELD(f32, 0x194) = func_0020D9C8(state, 2, D_006E0F00, FIELD(f32, 0x194));
    FIELD(f32, 0x198) = func_0020D9C8(state, 2, D_006E0F10, FIELD(f32, 0x198));
    FIELD(Key, 0x1a0) = func_0020D7F4(state, 2, D_006E0F20, FIELD(Key, 0x1a0));
    FIELD(f32, 0x1c0) = func_0020D9C8(state, 2, D_006E0F30, FIELD(f32, 0x1c0));
    FIELD(f32, 0x1c4) = func_0020D9C8(state, 2, D_006E0F40, FIELD(f32, 0x1c4));
    FIELD(f32, 0x1c8) = func_0020D9C8(state, 2, D_006E0F50, FIELD(f32, 0x1c8));
    FIELD(Key, 0x1d0) = func_0020D7F4(state, 2, D_006E0F60, FIELD(Key, 0x1d0));
    FIELD(f32, 0x1f0) = func_0020D9C8(state, 2, D_006E0F70, FIELD(f32, 0x1f0));
    func_00383338(data);
}
}
