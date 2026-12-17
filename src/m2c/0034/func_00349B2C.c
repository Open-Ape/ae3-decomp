#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0035AB88(Name *, const char *);
s32 func_00362178(const Name *);

void func_00349B2C(void *self, const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    func_00362178(&name);
}
