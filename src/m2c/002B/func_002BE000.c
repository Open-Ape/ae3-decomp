#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

void func_002BDF6C(void *, Pair *);

void func_002BE000(void *self) {
    Pair p;
    p.a = 0;
    p.b = 0;
    func_002BDF6C(self, &p);
}
