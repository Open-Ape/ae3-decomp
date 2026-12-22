#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, Name *);
void func_00462E90(void *, Name *);

extern const char D_007149D0[];
extern const char D_00714A08[];
extern u8 D_00698110[];

void func_00365E84(Name *name)
{
    Name copy = *name;
    func_001E0D74(func_003704E8(func_001E11E8(D_007149D0)), D_00714A08, &copy);
    func_00462E90(D_00698110, &copy);
}
