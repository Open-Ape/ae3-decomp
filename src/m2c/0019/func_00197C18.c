#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* Field roles are inferred from the resource names, packed transforms and virtual calls. */
typedef struct { s128 first, second; } Name;
typedef struct { s128 value; } Effect;

Effect *func_00165578(Effect *, Name *, s128);
void **EnemyEntity_create(Name *, u8 *, void *, s128, u128, s128);
s128 func_001825E8(s32);
u128 func_00182624(u8 *);
s32 func_00196A4C(void *, s32);

extern Name D_006D22C0;
extern s128 D_006D22E0;
extern s128 D_006D22F0;
extern Name D_006D2300;
extern M2C_UNK D_006D2320;

void func_00197C18(void *self, void **item)
{
    Name label;
    u8 *member = (u8 *)item + 0x1E0;
    /* matching device: keep the result immediately before the argument copy. */
    struct { Effect effect; Name other; } pair;
    s128 ones;
    s128 scale;
    s128 position;
    void **owner;
    void **object;
    void **child;

    func_00196A4C(M2C_FIELD(self, void **, 4) + 0x10, (s32)item);
    label = D_006D22C0;
    f32 one = 1.0f;
    ones = m2c_ee_ppacw_bits(one, one);
    scale = m2c_ee_ppacw(ones, ones);
    /* matching device: keep the scalar live until all four lanes are packed. */
    asm("" : "+r"(scale) : "r"(one));
    position = func_001825E8((s32)item);
    object = EnemyEntity_create(&label, member, &D_006D2320, position, func_00182624((u8 *)item), scale);
    child = M2C_FIELD(*object, void **(**)(void **, s128), 8)(object, D_006D22E0);
    if (child != NULL) {
        owner = M2C_FIELD(M2C_FIELD(self, void **, 4), void ***, 0x14);
        M2C_FIELD(*child, void (**)(void **, s32), 0xC)(
            child, M2C_FIELD(*owner, s32 (**)(void **, s128), 8)(owner, D_006D22F0));
        label = D_006D2300;
        pair.other = D_006D2300;
        func_00165578(&pair.effect, &pair.other, func_001825E8((s32)item));
        M2C_FIELD(*child, void (**)(void **), 0x1C)(child);
    }
    if (item != NULL) {
        M2C_FIELD(*item, void (**)(void **), 4)(item);
    }
}
