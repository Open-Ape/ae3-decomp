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
void func_004E0DE4(void *);
void * func_00373F84(void *);
extern char D_006E0A80[];
extern char D_006E0AB8[];
extern char D_006E0AD0[];
extern char D_006E0AE0[];
extern char D_006E0AF0[];
extern char D_006E12F0[];
extern char D_006E14D8[];

void func_002105A8(void *state)
{
    u8 data[0xD0];
    func_004E0DE4(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0A80, 0);
    FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0xA0) = func_0020D70C(state, 2, D_006E12F0, 0);
    FIELD(f32, 0xC0) = func_0020D9C8(state, 2, D_006E0AF0, 0);
    FIELD(u8, 0xC4) = func_0020D8FC(state, 2, D_006E14D8, FIELD(u8, 0xC4));
    func_00373F84(data);
}
}
