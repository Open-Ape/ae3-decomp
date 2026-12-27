/* Puppet_replaceTextureFrom returns s32 (as its definition does); with that the call sets v0 and the a0/s1 order after _Znwj follows. */
#include "common.h"
#include "name_compare.h"

#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    bool empty() const { return emptyName(lo) && emptyName(hi); }
};
struct Params_0030EF74 {
    u8 pad[0x160];
    Name first;
    u8 pad180[0x80];
    Name key;
    u8 pad220[0x198];
    s32 id;
};
struct Model_0030EF74 {
    u8 pad[0x80];
    s128 scale;
    u8 pad90[0x12];
    bool flagA2;
    u8 padA3[9];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
};

extern "C" {
extern u8 preference_photo_mode;
extern const Name D_00706160, D_00706180, D_007061A0, D_007061C0, D_007061E0, D_00706200, D_00706220;
Model_0030EF74 *_Znwj(u32);
Name *monkeyModel_getFarTextureName(Name *, s32);
void Puppet_constructWithFar(Model_0030EF74 *, void *, s128, s128, Name *, Name *, Name *);
void Puppet_construct(Model_0030EF74 *, void *, s128, s128, Name *, Name *);
s32 Puppet_replaceTextureFrom(Model_0030EF74 *, Name *, Name *, s32);
void Puppet_setDetailRange(Model_0030EF74 *, s32, f32, f32);
f32 distanceScale_getEnd();
f32 getMonkeyScale();
void Puppet_addShapes(Model_0030EF74 *, Name *);
void Puppet_addCollision(Model_0030EF74 *, Name *);
void monkeyModel_attachParts(Model_0030EF74 *, Params_0030EF74 *, u8);
void Puppet_createSimulations(Model_0030EF74 *);
s32 stage_isSnakeGame();
}

extern "C" Model_0030EF74 *monkeyModel_create(void *owner, s128 a, s128 b, Params_0030EF74 *params, u8 flag)
{
    struct { Name first, second, key, name; } work;
    work.first = params->first;
    monkeyModel_getFarTextureName(&work.second, params->id);
    if (preference_photo_mode) {
        work.key.hi = work.key.lo = 0;
        work.second.hi = work.second.lo = 0;
        work.first.hi = work.first.lo = 0;
    }
    Model_0030EF74 *model;
    if (!work.first.empty()) {
        Model_0030EF74 *created = _Znwj(0x180);
        work.key = D_00706160;
        Puppet_constructWithFar(created, owner, a, b, &params->key, &work.first, &work.key);
        model = created;
    } else if (!work.second.empty()) {
        Model_0030EF74 *created = _Znwj(0x180);
        work.key = D_00706180;
        work.name = D_007061A0;
        Puppet_constructWithFar(created, owner, a, b, &params->key, &work.name, &work.key);
        model = created;
        work.name = D_007061C0;
        Puppet_replaceTextureFrom(model, &work.name, &work.second, 1);
    } else {
        Model_0030EF74 *created = _Znwj(0x180);
        work.name = D_007061E0;
        Puppet_construct(created, owner, a, b, &params->key, &work.name);
        model = created;
    }
    if (!work.first.empty() || !work.second.empty()) {
        Puppet_setDetailRange(model, 0, 0.0f, 200.0f);
        Puppet_setDetailRange(model, 1, 200.0f, distanceScale_getEnd());
    }
    f32 scale = getMonkeyScale();
    model->flagBC = true;
    model->scale = m2c_ee_vec4_bits(scale, scale, scale, 0.0f);
    model->flagAC = false;
    work.name = D_00706200;
    Puppet_addShapes(model, &work.name);
    monkeyModel_attachParts(model, params, flag);
    Puppet_createSimulations(model);
    if (stage_isSnakeGame()) {
        work.name = D_00706220;
        Puppet_addCollision(model, &work.name);
        model->flagA2 = true;
    }
    return model;
}
