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
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_004E05F0(void *);
void * func_003768E0(void *);
extern char D_006E0AB8[];
extern char D_006E0AD0[];
extern char D_006E0C68[];
extern char D_006E0C70[];
extern char D_006E1210[];
extern char D_006E12D8[];
extern char D_006E12E0[];

void func_0020F988(void *state)
{
    u8 data[0x90];
    func_004E05F0(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E1210, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E12D8, 0);
    FIELD(f32, 0x84) = func_0020D9C8(state, 2, D_006E0C68, 0);
    FIELD(f32, 0x88) = func_0020D9C8(state, 2, D_006E0C70, FIELD(f32, 0x88));
    FIELD(f32, 0x8C) = func_0020D9C8(state, 2, D_006E12E0, FIELD(f32, 0x8C));
    func_003768E0(data);
}
}
