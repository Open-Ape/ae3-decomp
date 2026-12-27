#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/RangeSwitchEntity.h"

/* The name copies, position load and constructor stores suggest these layouts. */
struct Name { u128 lo, hi; };
struct Settings { Name first, second; u128 rest[9]; };
struct Entry { u128 position; u128 rest[6]; };
struct Group { void *head; };
struct Self {
    const void *vt;
    u8 pad[0x3C];
    u32 first, second, third, fourth;
    bool active;
    f32 radius;
    void *object;
    Group group;
    s32 limit;
    f32 angle;
};

extern "C" {
extern const char State_dash_ball_vtable[], D_0071B1E8[], D_0071B4D0[], D_0071B4E0[], D_0071B4F8[], D_0071B500[];
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(Self *, Name *);
void ValueInterfaceMap_construct(Group *);
void EntityModelSettings_construct(Settings *, RangeSwitchEntity *);
void EntityTransform_construct(Entry *);
void EntityModel_construct(void *, Settings *);
void ValueInterface_constructX(void *, f32);
void ValueInterfaceMap_add(Group *, void *, const char *);
s32 ValueInterfaceMap_get(Group *, const char *);
void ValueInterface_reqVelocity(void *, s128);
void ValueInterface_keepAsAngle(void *);
void ValueInterface_reqDst(void *, s128, f32);
}

extern "C" void State_dash_ball_construct(Self *self, RangeSwitchEntity *owner)
{
    /* matching device: the temporary name occupies a 0x30-byte stack slot. */
    struct { Name name; u128 pad; } slot;
    Settings settings;
    Entry entry;
    Octaword_fromText(&slot.name, D_0071B1E8);
    /* matching device: keep the group address in s4 across both registrations. */
    register Group *group asm("s4") = &self->group;
    /* matching device: materialize the group address before the base constructor. */
    __asm__("" : "+r"(group));
    EntityState_construct_base(self, &slot.name);
    /* matching device: share the scalar zero in s3 between the two states and their vectors. */
    register f32 start asm("s3") = 0.0f;
    f32 zero;
    /* matching device: end the register binding without emitting another move. */
    __asm__("" : "=r"(zero) : "0"(start));
    self->first = 0;
    self->second = 0;
    self->third = 0;
    /* matching device: order the group argument against the radius store. The empty asm reads no data. */
    __asm__("" : "+r"(group) : "m"(self->radius));
    self->vt = State_dash_ball_vtable;
    self->radius = 7.5f;
    self->fourth = 0;
    self->active = false;
    ValueInterfaceMap_construct(group);
    self->limit = 200;
    EntityModelSettings_construct(&settings, owner);
    EntityTransform_construct(&entry);
    entry.position = owner->position;
    Octaword_fromText(&slot.name, D_0071B4D0);
    settings.first = slot.name;
    Octaword_fromText(&slot.name, D_0071B4E0);
    settings.second = slot.name;
    void *object = ::operator new(0xE0);
    EntityModel_construct(object, &settings);
    self->object = object;
    void *first = ::operator new(0xF0);
    ValueInterface_constructX(first, zero);
    ValueInterfaceMap_add(group, first, D_0071B4F8);
    self->angle = 2.094395f;
    /* matching device: pack the scalar lanes with the EE operations. */
    s128 turn = m2c_ee_vec4_bits(zero, self->angle, zero, zero);
    ValueInterface_reqVelocity((void *)ValueInterfaceMap_get(group, D_0071B4F8), turn);
    ValueInterface_keepAsAngle((void *)ValueInterfaceMap_get(group, D_0071B4F8));
    void *second = ::operator new(0xF0);
    ValueInterface_constructX(second, zero);
    ValueInterfaceMap_add(group, second, D_0071B500);
    /* matching device: pack the unit vector with the same EE operations. */
    s128 unit = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, zero);
    ValueInterface_reqDst((void *)ValueInterfaceMap_get(group, D_0071B500), unit, 2.0f);
}
