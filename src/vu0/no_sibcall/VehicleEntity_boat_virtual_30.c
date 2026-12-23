#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

void func_003A5FF4(void *);
void func_003A6A98(void *, u128);
void func_00392310(void *);

typedef struct {
    u8 pad[0x8E0];
    v4sf m[4];
    u8 pad920[0xA0];
    u8 dirty;
    u8 pad9C1[0x1BF];
    v4sf pos;
} VehicleEntity_boat;

void VehicleEntity_boat_virtual_30(VehicleEntity_boat *self)
{
    v4sf t, r, p;
    func_003A5FF4(self);
    p = self->pos;
    t = __builtin_mips5900_vmulbc(15, self->m[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, self->m[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, self->m[2], p, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, self->m[3], p, 8, r);
    func_003A6A98(self, (u128)r);
    self->dirty = 0;
    func_00392310(self);
}
