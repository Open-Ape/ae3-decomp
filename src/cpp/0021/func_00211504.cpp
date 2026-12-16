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

extern "C" {
void func_0020D7F4(Key *, void *, int, const char *, const Key &);
void func_0035AB88(Key *, const char *);
void *func_00378070(void *);
extern char D_006E1648[];

void func_00211504(void *state, const char *name)
{
    struct { Key first, second; } data;
    Key fallback, initial;
    fallback.low = 0;
    fallback.high = 0;
    data.first.low = 0;
    data.first.high = 0;
    initial.low = 0;
    initial.high = 0;
    data.second.low = 0;
    data.second.high = 0;
    func_0035AB88(&initial, name);
    data.first = initial;
    fallback = data.second;
    func_0020D7F4(&initial, state, 2, D_006E1648, fallback);
    data.second = initial;
    func_00378070(&data);
}
}
