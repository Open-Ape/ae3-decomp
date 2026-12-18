/* matching device: -O2 -fno-schedule-insns orders the key address before
 * clearing the link at offset 12. */
#include "common.h"
#include "m2c_macros.h"

/* The paired quadword transfers suggest a 32-byte name. */
typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void func_0020B8F0(s32);
void func_0053ED20(void **, const Name *);
extern s32 D_00692714;
extern s32 D_006B0330;
extern const volatile Name D_006F7BC0;

void *func_002B981C(void)
{
    /* matching device: the two name copies are 64 bytes apart on the stack. */
    Name keys[3];
    void *obj;
    void *child;

    obj = _Znwj(0x60);
    M2C_FIELD(obj, s8 *, 4) = 0;
    M2C_FIELD(obj, s8 *, 5) = 0;
    M2C_FIELD(obj, s32 **, 0) = &D_006B0330;
    /* matching device: keep both reads from the global key distinct. */
    const volatile Name *src = &D_006F7BC0;
    M2C_FIELD(obj, void **, 0xC) = 0;
    /* matching device: hold the low half in t7 across the second volatile read. */
    register s128 low asm("t7") = src->a;

    M2C_FIELD(obj, _Bool *, 0x10) = 0;
    s128 b = src->b;
    M2C_FIELD(obj, s8 *, 0x40) = 0;
    keys[0].b = b;
    keys[0].a = low;
    M2C_FIELD(obj, s128 *, 0x20) = low;
    M2C_FIELD(obj, s128 *, 0x30) = keys[0].b;

    child = _Znwj(0xB0);
    keys[2].a = M2C_FIELD(obj, s128 *, 0x20);
    /* matching device: reuse t7 for the upper half after storing the lower half. */
    register s128 val asm("t7") = M2C_FIELD(obj, s128 *, 0x30);
    keys[2].b = val;
    func_0053ED20(child, &keys[2]);
    M2C_FIELD(obj, void **, 0xC) = child;
    func_0020B8F0((s32)child);
    D_00692714 = 0;
    return obj;
}
