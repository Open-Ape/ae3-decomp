#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void Octaword_fromText(Name *, const char *);
s32 func_00362178(const Name *);

void func_00349B2C(void *self, const char *text)
{
    Name name;
    Octaword_fromText(&name, text);
    func_00362178(&name);
}
