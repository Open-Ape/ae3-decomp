#include "common.h"

typedef struct { u128 a, b; } Name;
extern const Name D_0071E600;
s32 func_00362178(const Name *);
void func_00362730(s32, s32);
void func_0039FCE4(void *);

void func_00394F14(u8 *self)
{
    Name copy;
    u128 a = D_0071E600.a;
    u128 b = D_0071E600.b;
    /* matching device: keep the first lane live across the receiver copy. */
    asm("" : "+r"(self) : "r"(a));
    /* matching device: form the member address between the second load and the stack copy. */
    asm("addiu %0,%0,0xD30" : "+r"(self) : "r"(b) : "memory");
    copy.a = a;
    copy.b = b;
    s32 id = func_00362178(&copy);
    s32 limit = 0x7F;
    /* matching device: put the limit in the call delay slot. */
    asm("" : "+r"(limit));
    func_00362730(id, limit);
    func_0039FCE4(self);
}
