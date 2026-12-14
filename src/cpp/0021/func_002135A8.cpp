#include "common.h"

struct Key;
extern "C" void func_0035AB88(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { func_0035AB88(this, name); }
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
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
extern char D_006E0F90[], D_006E1D78[];
void func_004E0EA0(void *);
void *func_00371F70(void *);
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

void func_002135A8(void *state, const char *first, const char *second, const char *third) {
    u8 data[0x1f0];

    func_004E0EA0(data);
    FIELD(Key, 0x20) = Key(first);
    FIELD(Key, 0x40) = Key(second);
    FIELD(Key, 0x60) = Key(third);
    FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1D60, 0);
    FIELD(Key, 0xa0) = func_0020D70C(state, 2, D_006E1D68, 0);
    u8 a = func_0020D8FC(state, 2, D_006E0F90, 0);
    u8 b = func_0020D8FC(state, 2, D_006E1D78, 0);
    FIELD(u8, 0xc0) = a || b;
    FIELD(f32, 0xc4) = func_0020D9C8(state, 2, D_006E1CF0, 0.1f);
    FIELD(u8, 0xc8) = func_0020D8FC(state, 2, D_006E18D0, 0);
    FIELD(Key, 0xd0) = func_0020D70C(state, 2, D_006E1D00, 0);
    FIELD(Key, 0xf0) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0x110) = func_0020D70C(state, 2, D_006E12F0, 0);
    FIELD(f32, 0x130) = func_0020D9C8(state, 2, D_006E0AF0, FIELD(f32, 0x130));
    FIELD(u8, 0x134) = func_0020D8FC(state, 2, D_006E1C50, 0);
    FIELD(u8, 0x135) = func_0020D8FC(state, 2, D_006E18B0, 0);
    FIELD(u8, 0x1b0) = func_0020D8FC(state, 2, D_006E18C0, 0);
    FIELD(Key, 0x140) = func_0020D70C(state, 2, D_006E1040, 0);
    FIELD(Key, 0x170) = func_0020D7F4(state, 2, D_006E1A28, FIELD(Key, 0x170));
    FIELD(Key, 0x190) = func_0020D7F4(state, 2, D_006E1A38, FIELD(Key, 0x190));
    FIELD(u8, 0x1e0) = func_0020D8FC(state, 2, D_006E1D88, FIELD(u8, 0x1e0));
    FIELD(u8, 0x1e1) = func_0020D8FC(state, 2, D_006E1C88, FIELD(u8, 0x1e1));
    func_00371F70(data);
}
}
