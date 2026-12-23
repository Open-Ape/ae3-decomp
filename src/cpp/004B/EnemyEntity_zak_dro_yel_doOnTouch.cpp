#include "common.h"

/* Virtual slot 16 of the class with vtable EnemyEntity_zak_dro_yel_vtable: forwards to the member at 0xA0 with this as its
   base at 0x90. */
struct EnemyEntity_zak_dro_yel_Base { u8 bytes[16]; };
struct EnemyEntity_zak_dro_yel_Data { u8 bytes[16]; };
extern "C" void func_00191678(EnemyEntity_zak_dro_yel_Data *, EnemyEntity_zak_dro_yel_Base *, void *, int, int, const u128 &);

struct EnemyEntity_zak_dro_yel_Head { u8 pad[0x90]; };
struct EnemyEntity_zak_dro_yel_State : EnemyEntity_zak_dro_yel_Head, EnemyEntity_zak_dro_yel_Base { EnemyEntity_zak_dro_yel_Data data; };
struct EnemyEntity_zak_dro_yel : EnemyEntity_zak_dro_yel_State {
    void doOnTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_zak_dro_yel::doOnTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_zak_dro_yel_Base *base = this;
    func_00191678(&data, base, ctx, a, b, value);
}
