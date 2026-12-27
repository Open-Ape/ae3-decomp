#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
typedef struct Body Body;
void PlayerEffects_playSoundAtBody(Body **, const char *);
s32 BulletEntity_construct_base(void *, const void *, s32, s128, s128);
extern u8 BulletEntity_mgc_wave_vtable[], D_0070C5D8[];
extern const char D_0070C5C0[];

/* matching device: -fno-schedule-insns keeps the packed inputs in their original save slots. */
void *BulletEntity_mgc_wave_create(void *owner, s128 first, s128 second)
{
    PlayerEffects_playSoundAtBody((Body **)(M2C_FIELD(owner, u8 **, 4) + 0x3D0), D_0070C5C0);
    void *obj = _Znwj(0x90);
    BulletEntity_construct_base(obj, D_0070C5D8, 0, first, second);
    M2C_FIELD(obj, void **, 0x80) = owner;
    void *table = BulletEntity_mgc_wave_vtable;
    /* matching device: keep both packed inputs live through the owner store. */
    asm("" : : "r"(first), "r"(second));
    void *result = obj;
    /* matching device: prepare the return value before the table store and restore s1 first. */
    asm volatile("" : "+r"(result), "+r"(table) : "r"(obj), "r"(first));
    M2C_FIELD(obj, void **, 0) = table;
    return result;
}
