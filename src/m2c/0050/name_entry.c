/* matching device: sltu asm */
#include "m2c_ee_packed.h"

typedef struct { s128 lo, hi; } Name;

static inline int wordEqual(s128 a, s128 b)
{
    s64 same = m2c_ee_eq128(a, b);
    int result;
    __asm__("sltu %0, $0, %1" : "=r"(result) : "r"(same));
    return result;
}

typedef struct { s128 q[4]; } Data;
typedef struct { Name first, second; int status; Data data; } Entry;

void func_0050C88C(Entry *self, Name *first, Name *second, Data *data)
{
    Name empty;
    self->first = *first;
    self->second = *second;
    self->status = -1;
    self->data = *data;
    empty.lo = 0;
    empty.hi = 0;
    int hit = 0;
    if (m2c_ee_eq128(second->lo, empty.lo))
        hit = wordEqual(second->hi, empty.hi);
    if ((u8)hit)
        self->status = -2;
}
