/* matching device: compile with -Os -G0 --param max-pending-list-length=8 to preserve instruction order and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct { u8 pad[0x40]; v4si q40; v4si q50; } O;
typedef struct {
    u8 pad[0x20]; O *h20; u8 pad24[0x654]; u8 h678[0x1C]; u8 h694; u8 h695;
    u8 pad696[0x2A]; v4si q6C0; u8 pad6D0[0x2910]; u8 h2FE0[4];
} S;
extern u8 D_006354E9;
extern u8 D_006354E0;
s128 func_0019EDF4(u8 *);
void func_00184520(void *, v4si *, v4si *, v4si *);
s32 func_00275FF8(O *);
s32 func_0018BFA4(s32 *, s32);

s32 func_0019FEE0(S *self)
{
    u8 flag;
    u8 enabled;
    self->q6C0 = (v4si)func_0019EDF4((u8 *)self);
    u8 *dest = self->h678;
    flag = 0;
    if (D_006354E9) {
        flag = D_006354E0 == 0;
    }
    enabled = flag;
    /* matching device: end the flag calculation before storing both bytes. */
    __asm__("" : "+r"(flag));
    self->h694 = enabled;
    self->h695 = 1;
    {
        O *obj = self->h20;
        v4si b;
        v4si a;
        b = obj->q50;
        a = obj->q40;
        v4si *second = &b;
        func_00184520(dest, &a, second, &self->q6C0);
    }
    /* matching device: finish the vector call before reloading the object. */
    __asm__ volatile("" ::: "memory");
    func_0018BFA4((s32 *)self->h2FE0, func_00275FF8(self->h20));
    return 0;
}
