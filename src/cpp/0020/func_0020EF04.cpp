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
void func_004E08C0(void *);
int func_00381D50(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0C48[];
extern char D_006E0F80[];
extern char D_006E0F90[];
extern char D_006E0FA0[];
extern char D_006E0FB0[];
extern char D_006E0FC8[];
extern char D_006E0FD8[];
extern char D_006E0FE0[];

void func_0020EF04(void *state)
{
    u8 data[0x80];
    func_004E08C0(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AC0, 0);
    FIELD(s32, 0x60) = func_0020D9C8(state, 2, D_006E0C48, 0);
    FIELD(f32, 0x64) = func_0020D9C8(state, 2, D_006E0F80, FIELD(f32, 0x64));
    FIELD(u8, 0x68) = func_0020D8FC(state, 2, D_006E0F90, FIELD(u8, 0x68));
    FIELD(f32, 0x6C) = func_0020D9C8(state, 2, D_006E0FA0, FIELD(f32, 0x6C));
    FIELD(f32, 0x70) = func_0020D9C8(state, 2, D_006E0FB0, FIELD(f32, 0x70));
    FIELD(f32, 0x74) = func_0020D9C8(state, 2, D_006E0FC8, FIELD(f32, 0x74));
    FIELD(f32, 0x78) = func_0020D9C8(state, 2, D_006E0FD8, FIELD(f32, 0x78));
    FIELD(f32, 0x7C) = func_0020D9C8(state, 2, D_006E0FE0, FIELD(f32, 0x7C));
    func_00381D50(data);
}
}
