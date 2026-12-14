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
Key func_0035AB88(const char *) throw();
Key func_0020D70C(void *, int, const char *, const char *);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_004E0F00(void *);
void *func_00372DCC(void *);
extern char D_006E1B50[];
extern char D_006E1D38[];
extern char D_006E1CF0[];
extern char D_006E1D48[];
extern char D_006E0AD0[];
extern char D_006E12F0[];
extern char D_006E0AF0[];

void func_002133E8(void *state, const char *a, const char *b, const char *c) {
    u8 data[0x120];

    func_004E0F00(data);
    FIELD(Key, 0x20) = func_0035AB88(a);
    FIELD(Key, 0x40) = func_0035AB88(b);
    FIELD(Key, 0x60) = func_0035AB88(c);
    FIELD(Key, 0xa0) = func_0020D70C(state, 2, D_006E1B50, 0);
    FIELD(s32, 0xc0) = (s32)func_0020D9C8(state, 2, D_006E1D38, 0);
    FIELD(f32, 0xc8) = func_0020D9C8(state, 2, D_006E1CF0, 0.1f);
    FIELD(f32, 0xc4) = func_0020D9C8(state, 2, D_006E1D48, 3.0f);
    FIELD(Key, 0xd0) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0xf0) = func_0020D70C(state, 2, D_006E12F0, 0);
    FIELD(f32, 0x110) = func_0020D9C8(state, 2, D_006E0AF0, FIELD(f32, 0x110));
    func_00372DCC(data);
}
}
