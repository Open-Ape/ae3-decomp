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

extern "C" {
void func_0020D7F4(Key *, void *, int, const char *, Key);
void func_0035AB88(Key *, const char *);
void *func_00377AB0(void *);
extern char D_006E16C8[];
Key func_0020D70C(void *, int, const char *, const char *);
extern char D_006E0AC0[];

void func_002117C4(void *state, const char *name)
{
    struct { Key first, second; Key third; } data;
    Key initial;
    initial.low = 0;
    initial.high = 0;
    data.first.low = 0;
    data.first.high = 0;
    data.second.low = 0;
    data.second.high = 0;
    data.third.low = 0;
    data.third.high = 0;
    func_0035AB88(&initial, name);
    data.first = initial;
    /* matching device: reuse the same result slot for all three lookups. */
    new (&initial) Key(func_0020D70C(state, 2, D_006E0AC0, 0));
    data.second = initial;
    func_0020D7F4(&initial, state, 2, D_006E16C8, data.third);
    data.third = initial;
    func_00377AB0(&data);
}
}
