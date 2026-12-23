#include "common.h"

/* Virtual slot 16 of the class with vtable EnemyEntity_base_vtable: forwards to the member at 0x80 with this as its
   base at 0x70. */
struct EnemyEntity_base_Base { u8 bytes[16]; };
struct EnemyEntity_base_Data { u8 bytes[16]; };
extern "C" void func_0016FFD8(EnemyEntity_base_Data *, EnemyEntity_base_Base *, void *, int, int, const u128 &);

struct EnemyEntity_base_Head { u8 pad[0x70]; };
struct EnemyEntity_base_State : EnemyEntity_base_Head, EnemyEntity_base_Base { EnemyEntity_base_Data data; };
struct EnemyEntity_base : EnemyEntity_base_State {
    void doOnTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_base::doOnTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_base_Base *base = this;
    func_0016FFD8(&data, base, ctx, a, b, value);
}
