#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register v4sf vz asm("vf0");

static inline u128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    v4si v = __builtin_mips5900_ppacw(zw, xy);
    return (u128)v;
}

static inline v4sf Up()
{
    v4sf up;
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    return up;
}

static inline u128 UnitY()
{
    v4sf up = Up();
    return (u128)up;
}

static inline u128 NegativeUnitY()
{
    v4sf down;
    down = __builtin_mips5900_vsub(15, vz, vz, down);
    v4sf up = Up();
    down = __builtin_mips5900_vsub(15, down, up, down);
    return (u128)down;
}

/* One bone of a hanging chain and the body joint it must stay clear of. Field names are inferred. */
struct ChainBone {
    const char *name;
    s32 parent;
    f32 weight;
    f32 stiffness;
    f32 scale;
    const char *bodyJoint;
    f32 bodyRadius;
};

struct ChainSetup {
    s32 count;
    const ChainBone *bones;
    const char *prefix;
    const char *rootJoint;
    u128 offset;
    u128 up;
    f32 maxAngle;
    f32 minWeight;
};

struct Rig;
struct Model {
    u8 pad[0xC];
    Rig *rig;
};
struct Actor {
    u8 pad[0x2E4];
    Model *model;
};
struct Owner {
    void *vtbl;
    Actor *actor;
};

extern "C" {
void func_0033BC38(Rig *, s32, const ChainSetup &, s32);
void func_003307D4(Owner *);
void func_003308D0(Owner *, s32);
void func_003309C8(Owner *);
void func_00330AE8(Owner *, s32);
}

/* matching device: the setup is filled in a local and copied to the block the callee reads. */
static inline void AttachChain(Rig *rig, s32 slot, const ChainBone *bones, s32 count, const char *prefix,
                               const char *rootJoint, u128 offset, u128 up, f32 maxAngle, f32 minWeight)
{
    ChainSetup param;
    ChainSetup setup;
    setup.bones = bones;
    setup.prefix = prefix;
    setup.count = count;
    setup.rootJoint = rootJoint;
    setup.offset = offset;
    setup.up = up;
    setup.maxAngle = maxAngle;
    setup.minWeight = minWeight;
    param = setup;
    func_0033BC38(rig, slot, param, 0);
}

void func_003307D4(Owner *owner)
{
    const ChainBone bones[] = {
        { "Lf1", -1, 1.0f, 0.9f, 1.0f, 0, 0.0f },
        { "Lf2", 0, 0.6f, 1.0f, 1.0f, "jnt_spin1", 1.65f },
        { "Lf3", 1, 0.4f, 0.0f, 0.0f, "jnt_legL1", 1.8f },
        { "Ls1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "Ls2", 3, 0.5f, 1.0f, 1.0f, "jnt_legL1", 1.4f },
        { "Ls3", 4, 0.3f, 0.0f, 0.0f, "jnt_legL1", 1.4f },
        { "Lb1", -1, 1.0f, 0.6f, 1.0f, 0, 0.0f },
        { "Lb2", 6, 0.6f, 0.85f, 1.0f, "jnt_spin2", 1.5f },
        { "Lb3", 7, 0.3f, 0.85f, 1.0f, "jnt_pelvis", 2.0f },
        { "Lb4", 8, 0.1f, 0.0f, 0.0f, "jnt_pelvis", 1.5f },
        { "Rb1", -1, 1.0f, 0.6f, 1.0f, 0, 0.0f },
        { "Rb2", 10, 0.6f, 0.9f, 1.0f, "jnt_spin2", 1.5f },
        { "Rb3", 11, 0.3f, 0.9f, 1.0f, "jnt_pelvis", 2.0f },
        { "Rb4", 12, 0.1f, 0.0f, 0.0f, "jnt_pelvis", 1.5f },
        { "Rs1", -1, 1.0f, 0.8f, 1.0f, 0, 0.0f },
        { "Rs2", 14, 0.7f, 0.6f, 1.0f, "jnt_spin1", 1.25f },
        { "Rs3", 15, 0.3f, 0.0f, 0.0f, "jnt_pelvis", 1.25f },
        { "Rf1", -1, 1.0f, 0.9f, 1.0f, 0, 0.0f },
        { "Rf2", 17, 0.6f, 1.0f, 1.0f, "jnt_spin1", 1.55f },
        { "Rf3", 18, 0.4f, 0.0f, 0.0f, "jnt_legR1", 2.5f },
    };
    AttachChain(owner->actor->model->rig, 0, bones, 20, "jnt_huku_", "jnt_spin1",
                Vec4(0.0f, 0.0f, 0.0f, 0.0f), UnitY(), 0.1745329f, 0.01f);
    func_003308D0(owner, 1);
}

void func_003308D0(Owner *owner, s32 slot)
{
    const ChainBone bones[] = {
        { "L1", -1, 1.0f, 0.5f, 0.7f, 0, 0.0f },
        { "L2", 0, 0.5f, 0.0f, 0.0f, 0, 0.0f },
        { "R1", -1, 1.0f, 0.5f, 0.7f, 0, 0.0f },
        { "R2", 2, 0.5f, 0.0f, 0.0f, 0, 0.0f },
    };
    AttachChain(owner->actor->model->rig, slot, bones, 4, "jnt_hair", "jnt_neck",
                Vec4(-4.0f, 5.0f, 6.0f, 0.0f), NegativeUnitY(), 0.20943949f, 0.02f);
}

void func_003309C8(Owner *owner)
{
    const ChainBone bones[] = {
        { "bl1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "bl2", 0, 0.9f, 1.0f, 1.0f, "jnt_legL1", 1.4f },
        { "bl3", 1, 0.6f, 0.0f, 0.0f, "jnt_legL1", 1.4f },
        { "br1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "br2", 3, 0.9f, 1.0f, 1.0f, "jnt_legR1", 1.4f },
        { "br3", 4, 0.6f, 0.0f, 0.0f, "jnt_legR1", 1.4f },
        { "fl1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "fl2", 6, 0.85f, 0.0f, 0.0f, "jnt_legL2", 2.4f },
        { "fr1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "fr2", 8, 0.85f, 0.0f, 0.0f, "jnt_legR2", 2.45f },
    };
    AttachChain(owner->actor->model->rig, 0, bones, 10, "jnt_skirt_", "jnt_root",
                Vec4(0.0f, -1.1f, 0.3f, 0.0f), UnitY(), 0.43633226f, 0.1f);
    func_00330AE8(owner, 1);
}

void func_00330AE8(Owner *owner, s32 slot)
{
    const ChainBone bones[] = {
        { "l1", -1, 1.0f, 0.9f, 1.15f, 0, 0.0f },
        { "l2", 0, 0.2f, 0.95f, 1.25f, 0, 0.0f },
        { "l3", 1, 0.17f, 0.0f, 0.0f, 0, 0.0f },
        { "l4", 0, 0.9f, 0.98f, 1.15f, 0, 0.0f },
        { "l5", 3, 0.2f, 0.0f, 0.0f, 0, 0.0f },
        { "r1", -1, 1.0f, 0.9f, 1.15f, 0, 0.0f },
        { "r2", 5, 0.4f, 0.96f, 1.25f, 0, 0.0f },
        { "r3", 6, 0.2f, 0.0f, 0.0f, 0, 0.0f },
        { "r4", 5, 0.8f, 0.98f, 1.15f, 0, 0.0f },
        { "r5", 8, 0.17f, 0.0f, 0.0f, 0, 0.0f },
    };
    AttachChain(owner->actor->model->rig, slot, bones, 10, "jnt_hair_", "jnt_neck",
                Vec4(0.0f, 4.0f, 5.0f, 0.0f), UnitY(), 0.5235987f, 0.0f);
}
