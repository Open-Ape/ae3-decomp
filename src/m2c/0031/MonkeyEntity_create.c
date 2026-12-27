#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
s32 monkey_isFree(void *);
void *monkeyProfile_find(const void *);
void MonkeyEntity_construct(void *, s32, s32, s128, s128, s32, s32, s32, s32);

void *MonkeyEntity_create(const void *owner, s128 arg1, s128 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    /* matching device: preserve both packed inputs across the lookup and allocation. */
    register s128 left asm("s1") = arg1;
    register s128 right asm("s2") = arg2;

    if (monkey_isFree(M2C_FIELD(monkeyProfile_find(owner), void **, 0x3B8)) != 0) {
        void *object = _Znwj(0x300);
        /* matching device: emit both zero stores before passing the 32-byte key. */
        volatile s128 key[2];
        key[0] = 0;
        key[1] = 0;

        /* matching device: prepare a1 before the key pointer and the first packed argument. */
        register const void *parent asm("a1") = owner;
        asm("" : "+r"(parent));
        volatile s128 *ptr = key;
        /* matching device: hold the first packed argument until the key pointer is ready. */
        asm("" : "+r"(left));
        MonkeyEntity_construct(object, (s32)parent, (s32)ptr, left, right, arg3, arg4, arg5, arg6);
        return object;
    }
    return 0;
}
