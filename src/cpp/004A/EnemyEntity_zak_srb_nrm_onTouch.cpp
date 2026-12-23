#include "common.h"

/* Virtual slot 5 of the class with vtable EnemyEntity_zak_srb_nrm_vtable: forwards to the member at 0x70 with this as its
   base at 0x60. */
struct EnemyEntity_zak_srb_nrm_Base { u8 bytes[16]; };
struct EnemyEntity_zak_srb_nrm_Data { u8 bytes[16]; };
extern "C" void func_001A84F0(EnemyEntity_zak_srb_nrm_Data *, EnemyEntity_zak_srb_nrm_Base *, void *, int, int, const u128 &);

struct EnemyEntity_zak_srb_nrm_Head { u8 pad[0x60]; };
struct EnemyEntity_zak_srb_nrm_State : EnemyEntity_zak_srb_nrm_Head, EnemyEntity_zak_srb_nrm_Base { EnemyEntity_zak_srb_nrm_Data data; };
struct EnemyEntity_zak_srb_nrm : EnemyEntity_zak_srb_nrm_State {
    void onTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_zak_srb_nrm::onTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_zak_srb_nrm_Base *base = this;
    func_001A84F0(&data, base, ctx, a, b, value);
}
