#include "common.h"
void func_003883D4(void *);
void _ZdlPv(void *);
void *_Znwj(unsigned);
void func_0038822C(u8 *, const char *);
s32 *func_002716BC(void);
void Octaword_fromText(void *, const char *);
void func_00371424(s32 *, s32, s32);

void func_0038869C(u8 **slot, const char *name)
{
    u128 key[2];
    u8 *p = *slot;
    s32 *registry;

    if (p) {
        func_003883D4(p);
        _ZdlPv(p);
    }
    p = _Znwj(0xB0);

    func_0038822C(p, name);
    *slot = p;
    registry = func_002716BC();
    Octaword_fromText(key, name);

    s32 *owner = registry;
    /* matching device: reserve a2 for the flag and keep the receiver live until the key is ready. */
    register s32 on asm("a2") = 1;
    asm("" : "+r"(owner));
    func_00371424(owner, (s32)key, on);
}
