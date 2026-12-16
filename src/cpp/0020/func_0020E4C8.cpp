#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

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
f32 func_0020D9C8(void *, int, const char *, f32);
void *func_0037C5E8(void *);
extern char D_006E0AB8[];
extern char D_006E0C88[];
extern char D_006E0C98[];
extern char D_006E0CA8[];

void func_0020E4C8(void *state)
{
    u8 data[0x90];
    Key temp;
    FIELD(Key, 0x0).low = 0;
    FIELD(Key, 0x0).high = 0;
    temp.low = 0;
    temp.high = 0;
    FIELD(Key, 0x60).low = 0;
    FIELD(Key, 0x60).high = 0;
    FIELD(Key, 0x40).low = 0;
    FIELD(Key, 0x40).high = 0;
    FIELD(Key, 0x20).low = 0;
    FIELD(Key, 0x20).high = 0;
    FIELD(f32, 0x80) = 1.5f;
    new (&temp) Key(func_0020D70C(state, 2, D_006E0AB8, 0));
    FIELD(Key, 0x20) = temp;
    new (&temp) Key(func_0020D70C(state, 2, D_006E0C88, 0));
    FIELD(Key, 0x40) = temp;
    new (&temp) Key(func_0020D70C(state, 2, D_006E0C98, 0));
    FIELD(Key, 0x60) = temp;
    FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E0CA8, FIELD(f32, 0x80));
    func_0037C5E8(data);
}
}
