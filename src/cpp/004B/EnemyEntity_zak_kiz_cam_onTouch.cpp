#include "common.h"

/* Virtual slot 5 of the class with vtable EnemyEntity_zak_kiz_cam_vtable: forwards to the member at 0x90 with this as its
   base at 0x80. */
struct EnemyEntity_zak_kiz_cam_Base { u8 bytes[16]; };
struct EnemyEntity_zak_kiz_cam_Data { u8 bytes[16]; };
extern "C" void func_0019B10C(EnemyEntity_zak_kiz_cam_Data *, EnemyEntity_zak_kiz_cam_Base *, void *, int, int, const u128 &);

struct EnemyEntity_zak_kiz_cam_Head { u8 pad[0x80]; };
struct EnemyEntity_zak_kiz_cam_State : EnemyEntity_zak_kiz_cam_Head, EnemyEntity_zak_kiz_cam_Base { EnemyEntity_zak_kiz_cam_Data data; };
struct EnemyEntity_zak_kiz_cam : EnemyEntity_zak_kiz_cam_State {
    void onTouch(void *ctx, int a, int b, u128 value);
};

void EnemyEntity_zak_kiz_cam::onTouch(void *ctx, int a, int b, u128 value)
{
    EnemyEntity_zak_kiz_cam_Base *base = this;
    func_0019B10C(&data, base, ctx, a, b, value);
}
