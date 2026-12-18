#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct Key Key;
typedef struct Entry Entry;
Entry *func_0020B130(const Key *);
void *func_0020B3F4(void *, void *);
int func_0020B468(char *);
s32 func_0020B470(void *);
extern s128 D_00707740;

s32 func_0056E4FC(void *self)
{
    void *slot;
    s32 empty;
    /* matching device: hold the byte result in t6 through the exit paths. */
    register s32 result asm("t6");
    void **entry;
    void *field;

    empty = 0;
    slot = self + 0x20;
    s32 first = EQ128_ZERO(M2C_FIELD(self, s128 *, 0));
    /* matching device: set up the first handle argument between the two key tests. */
    register void *handle asm("a0") = slot;
    if (first != 0)
        empty = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x10)) != 0;

    result = 0;
    if (!(empty & 0xFF)) {
        /* matching device: retain the argument in a0 until the handle check. */
        __asm__("" : "+r"(handle));
        if (!func_0020B470(handle)) {
            func_0020B3F4(slot, func_0020B130(self));
            if (!func_0020B470(slot))
                return 0;
        }
        entry = (void **)func_0020B468(slot);
        field = M2C_FIELD(*entry, void *(**)(void **, s128), 8)(entry, D_00707740);
        result = 0;
        if (field != NULL)
            result = M2C_FIELD(field, u8 *, 4);
    }
    return result;
}
