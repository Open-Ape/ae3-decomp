#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
s32 sound_play();
void vehicle_playBoardingSounds();
void vehicle_playRideSmoke();
extern Key D_0071FA90;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }
void VehicleEntity_tank_onEnter(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s128 temp_acc;
    s128 temp_acc_2;
    s128 temp_vf1;

    vehicle_playBoardingSounds();
    temp_vf1 = M2C_FIELD(arg0, s128 *, 0xB20);
    temp_acc = EE_vmulax_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x950), temp_vf1);
    M2C_FIELD(arg0, s8 *, 0xA34) = 1;
    temp_acc_2 = EE_vmadday_xyzw(temp_acc, (s128) M2C_FIELD(arg0, s128 *, 0x960), temp_vf1);
    M2C_FIELD(arg0, s32 *, 0xA38) = 2;
    vehicle_playRideSmoke(arg0, EE_qmfc2_ni(EE_vmaddw_xyzw(EE_vmaddaz_xyzw(temp_acc_2, (s128) M2C_FIELD(arg0, s128 *, 0x970), temp_vf1), (s128) M2C_FIELD(arg0, s128 *, 0x980), temp_vf1)));
    *(Key *)sp = D_0071FA90;
    M2C_FIELD(arg0, s32 *, 0xB10) = sound_play(sp);
}
