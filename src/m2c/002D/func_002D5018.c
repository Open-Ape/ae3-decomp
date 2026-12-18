#include "common.h"

/* Key layout follows the hash and equality checks in func_003B7A00. */
typedef struct Key {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;
typedef struct Entry Entry;
typedef struct Table Table;

extern void *D_00649434;
s32 func_00284178(void);
void func_003AFC08(char *);
Entry *func_003B7A00(Table *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
s32 func_002D4990(s32, s32);
s32 func_002D4094(s32, void *, s32, s32, s32, f32, f32, f32, f32);
s32 func_002D4C48(s32, s32, s32, s32);
void func_003B7798(void *, s32);

void func_002D5018(s32 flags, u32 *source, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: align the six-word key in the 32-byte stack slot. */
    Key key __attribute__((aligned(16)));
    /* matching device: preserve the input in s2 and the low flag in s3 across calls. */
    register u32 *input asm("s2") = source;
    register s32 bit asm("s3") = flags & 1;
    s32 extra = flags & 2;
    asm("" : "+r"(bit));

    if (func_00284178() == 0) {
        Table *manager = *(Table **)((u8 *)D_00649434 + 0x30);
        func_003AFC08((char *)&key);
        /* matching device: end the input's live range with the store. */
        asm("" : "+r"(input));
        key.data = input;
        key.n = 3;

        /* matching device: reuse s2 for the handle across both paths. */
        register Entry *handle asm("s2") = func_003B7A00(manager, &key);
        func_003B76D0(manager, handle);
        /* matching device: consume the call result in v0 before testing the flag. */
        register s32 initial asm("v0") = func_003B7740(manager, 0.0f);
        asm("" : "+r"(initial));
        s32 value = initial;
        if (extra) {
            value = func_002D4990(value, bit);
        }

        /* matching device: retain the 64-bit save of s0. A general clobber saves 128 bits.
           The scratch output is never read. */
        register s32 scratch asm("s0");
        asm volatile("" : "=&r"(scratch));
        s32 result = func_002D4094(value, handle, bit, a, b, x, y, z, w);
        if (extra) {
            result = func_002D4C48(result, bit, a, c);
        }
        func_003B7798(manager, result);
    }
}
