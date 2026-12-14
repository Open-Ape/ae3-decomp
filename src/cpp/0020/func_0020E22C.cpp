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
void func_004E082C(void *);
void *func_003839BC(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0AE0[];
extern char D_006E0C20[];
extern char D_006E0C30[];
extern char D_006E0C38[];
extern char D_006E0C48[];

void func_0020E22C(void *state) {
    u8 data[0xc0];

    func_004E082C(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AC0, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x90) = func_0020D7F4(state, 2, D_006E0C20, FIELD(Key, 0x90));
    FIELD(f32, 0xb4) = func_0020D9C8(state, 2, D_006E0C30, FIELD(f32, 0xb4));
    FIELD(f32, 0xb0) = func_0020D9C8(state, 2, D_006E0C38, FIELD(f32, 0xb0));
    FIELD(s32, 0x80) = (s32)func_0020D9C8(state, 2, D_006E0C48, (f32)FIELD(s32, 0x80));
    func_003839BC(data);
}
}
