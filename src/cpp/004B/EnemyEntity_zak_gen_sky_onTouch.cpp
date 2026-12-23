#include "common.h"

/* Virtual slot 5 of the class with vtable EnemyEntity_zak_gen_sky_vtable: forwards to the member at 0xA0 with this as its
   base at 0x90. */
struct EnemyEntity_zak_gen_sky_Base { u8 bytes[16]; };
struct EnemyEntity_zak_gen_sky_Data { u8 bytes[16]; };
extern "C" void func_00196A04(EnemyEntity_zak_gen_sky_Data *, EnemyEntity_zak_gen_sky_Base *, void *, int, int, const u128 &);

struct EnemyEntity_zak_gen_sky_Head { u8 pad[0x90]; };
struct EnemyEntity_zak_gen_sky_State : EnemyEntity_zak_gen_sky_Head, EnemyEntity_zak_gen_sky_Base { EnemyEntity_zak_gen_sky_Data data; };
struct EnemyEntity_zak_gen_sky : EnemyEntity_zak_gen_sky_State {
    void onTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_zak_gen_sky::onTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_zak_gen_sky_Base *base = this;
    func_00196A04(&data, base, ctx, a, b, value);
}
