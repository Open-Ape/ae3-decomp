/* matching device: -fno-gcse preserves both forms of the slot address. */
#include "common.h"

void _ZdlPv(void *);
void func_001F0268(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_0038D4FC(void *);
void func_0038DA5C(void *, s32);

/* The byte flag and offsets 4, 8 and 12 repeat in each 32-byte slot. */
typedef struct { u8 active; s32 type; void *handle; s32 id; u8 pad[16]; } Slot;

void func_0038B048(u32 base, s32 index)
{
    u32 off = (u32)index << 5;
    Slot *p = (Slot *)(off + base);
    /* matching device: retain the byte address of the active flag. */
    asm("" : "+r"(p));
    if (p->active) {
        if ((u8)func_0037052C(p->id))
            func_001F0268(func_003704E8(p->id));

        if (((Slot *)(base + off))->type != 5) {
            /* matching device: keep the first handle address in s0 before indexing. */
            register u32 field asm("s0") = base + 8;
            void **slot = (void **)(off + field);
            func_0038DA5C(*slot, 13);
            func_0038D4FC(*slot);
            void *item = *slot;
            if (item) {
                func_0038D4FC(item);
                _ZdlPv(item);
            }
        }

        u32 active = off + base;
        /* matching device: form the handle address separately from the active byte. */
        asm("" : "+r"(off));
        ((Slot *)(base + off))->handle = 0;
        *(u8 *)active = 0;
    }
}
