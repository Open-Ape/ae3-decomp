#include "common.h"
#include "m2c_ee_packed.h"

/* The name copies, position load and constructor stores suggest these layouts. */
struct Name { u128 lo, hi; };
struct Settings { Name first, second; u128 rest[9]; };
struct Entry { u128 position; u128 rest[6]; };
struct Owner { u128 pad[3], position; };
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
void func_0037B43C(Group *);
void func_0037E7A8(Settings *, Owner *);
void func_00379864(Entry *);
void func_0037F5DC(void *, Settings *);
void func_0038A8C0(void *, f32);
void func_0037B0B4(Group *, void *, const char *);
s32 func_0037B2D4(Group *, const char *);
void func_0038A548(void *, s128);
void func_0038A64C(void *);
void func_0038A5E8(void *, s128, f32);
}

extern "C" void State_dash_ball_construct(Self *self, Owner *owner)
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
    func_0037B43C(group);
    self->limit = 200;
    func_0037E7A8(&settings, owner);
    func_00379864(&entry);
    entry.position = owner->position;
    Octaword_fromText(&slot.name, D_0071B4D0);
    settings.first = slot.name;
    Octaword_fromText(&slot.name, D_0071B4E0);
    settings.second = slot.name;
    void *object = ::operator new(0xE0);
    func_0037F5DC(object, &settings);
    self->object = object;
    void *first = ::operator new(0xF0);
    func_0038A8C0(first, zero);
    func_0037B0B4(group, first, D_0071B4F8);
    self->angle = 2.094395f;
    /* matching device: pack the scalar lanes with the EE operations. */
    s128 turn = m2c_ee_vec4_bits(zero, self->angle, zero, zero);
    func_0038A548((void *)func_0037B2D4(group, D_0071B4F8), turn);
    func_0038A64C((void *)func_0037B2D4(group, D_0071B4F8));
    void *second = ::operator new(0xF0);
    func_0038A8C0(second, zero);
    func_0037B0B4(group, second, D_0071B500);
    /* matching device: pack the unit vector with the same EE operations. */
    s128 unit = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, zero);
    func_0038A5E8((void *)func_0037B2D4(group, D_0071B500), unit, 2.0f);
}
