#include "common.h"

/* Virtual slot 5 of the class with vtable EnemyEntity_zak_ape_ufo_vtable: forwards to the member at 0x70 with this as its
   base at 0x60. */
struct EnemyEntity_zak_ape_ufo_Base { u8 bytes[16]; };
struct EnemyEntity_zak_ape_ufo_Data { u8 bytes[16]; };
extern "C" void func_001AF27C(EnemyEntity_zak_ape_ufo_Data *, EnemyEntity_zak_ape_ufo_Base *, void *, int, int, const u128 &);

struct EnemyEntity_zak_ape_ufo_Head { u8 pad[0x60]; };
struct EnemyEntity_zak_ape_ufo_State : EnemyEntity_zak_ape_ufo_Head, EnemyEntity_zak_ape_ufo_Base { EnemyEntity_zak_ape_ufo_Data data; };
struct EnemyEntity_zak_ape_ufo : EnemyEntity_zak_ape_ufo_State {
    void onTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_zak_ape_ufo::onTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_zak_ape_ufo_Base *base = this;
    func_001AF27C(&data, base, ctx, a, b, value);
}
