#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

void func_002BDF00(void *, Pair *);

void func_002BDFD8(void *self) {
    Pair p;
    p.a = 0;
    p.b = 0;
    func_002BDF00(self, &p);
}
