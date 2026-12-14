#include "common.h"

extern int func_0010EE38(u8 *, const char *);
extern void func_0010F00C(u8 *, int);

void func_0010EFE0(u8 *self, const char *name)
{
    func_0010F00C(self, func_0010EE38(self, name));
}
