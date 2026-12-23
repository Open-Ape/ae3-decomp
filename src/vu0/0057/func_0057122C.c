#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;
extern const Name D_00707E30;
s128 func_004C1B3C(void *, s128, s128, void *);
void *MGSDogTagEntity_create(const Name *, s128, s128, s32);

void func_0057122C(u8 *self)
{
    if (self[0xA0]) {
        u8 *owner = *(u8 **)(self + 4);
        u8 *transform = *(u8 **)(owner + 0x14);
        void *scene = *(void **)(owner + 0x30);
        Vec start = *(Vec *)(transform + 0x40);
        Vec dir = *(Vec *)(transform + 0x50);
        s128 end;
        Name name;
        if (scene) {
            Vec d = __builtin_mips5900_vmulf(15, dir, 30.0f, dir);
            Vec point = __builtin_mips5900_vadd(15, start, d, d);
            end = func_004C1B3C(scene, (s128)start, (s128)point, 0);
        } else {
            end = (s128)start;
        }
        name.a = D_00707E30.a;
        name.b = D_00707E30.b;
        MGSDogTagEntity_create(&name, (s128)start, end, *(s32 *)(*(u8 **)(owner + 8) + 0x3B8));
        self[0xA0] = 0;
    }
}
