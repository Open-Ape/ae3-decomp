#include "common.h"
#include "m2c_macros.h"

void func_0039FE58(void *);

void func_0039FC94(void *p, const s128 *src, _Bool value)
{
    func_0039FE58(p);
    M2C_FIELD(p, _Bool *, 0x20) = value;
    M2C_FIELD(p, s128 *, 0) = src[0];
    M2C_FIELD(p, s128 *, 0x10) = src[1];
}
