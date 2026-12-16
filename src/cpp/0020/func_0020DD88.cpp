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
void *func_00382E28(void *);
Key func_0035AB88(const char *);
extern char D_006E0AA8[];
extern char D_006E0AB8[];
extern char D_006E0AC0[];

void func_0020DD88(void *state)
{
    u8 data[0xA0];
    FIELD(Key, 0x0).low = 0;
    FIELD(Key, 0x0).high = 0;
    FIELD(Key, 0x80).low = 0;
    FIELD(Key, 0x80).high = 0;
    FIELD(Key, 0x40).low = 0;
    FIELD(Key, 0x40).high = 0;
    FIELD(Key, 0x20).low = 0;
    FIELD(Key, 0x20).high = 0;
    FIELD(Key, 0x60) = func_0035AB88(D_006E0AA8);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AC0, 0);
    func_00382E28(data);
}
}
