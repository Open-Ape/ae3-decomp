/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the two teardown routines and the timer setters. */
struct Part { u8 pad[0x4D]; bool active; };
struct Model { u8 pad[0x20]; Part *part; };
struct Node { u8 pad[0xC]; Model *model; };
struct Actor {
    u8 pad[0xD0];
    s128 vector;
    u8 padE0[0x80];
    f32 f160, f164;
    u8 pad168[8];
    f32 f170, f174, f178, f17C, f180;
    u8 pad184[8];
    f32 f18C, f190, f194;
    u8 pad198[0x14C];
    Node *node;
    u8 pad2E8[0x629];
    bool active;
};
struct S_3319A4;
struct Target {
    u8 pad[0x200];
    u8 data[0x40];
    f32 time;
    f32 length;
    f32 (*callback)(f32);
    f32 start, end, value;
};
struct Link { u8 pad[0x38]; Target *target; };
struct Self {
    const char *vt;
    u8 pad[0x1C];
    Actor *actor;
    u8 pad24[8];
    Link *link;
};

extern "C" {
extern const char D_006B2930[], D_006B1BC0[];
extern f32 D_00635488;
extern void *D_00697178;
f32 func_0057F64C(f32);
void func_003319A4(S_3319A4 *, m2c_ee_v4si, s32, f32);
void func_0033C35C(void *, s32);
void func_00351358(void *);

void func_00595FCC(Self *self)
{
    self->vt = D_006B2930;
    Actor *actor = self->actor;
    Target *target = self->link->target;
    f32 zero = 0.0f;
    /* matching device: pack the four zero lanes with ppacw. */
    actor->vector = m2c_ee_vec4_bits(zero, zero, zero, zero);
    actor->f18C = zero;
    actor->f194 = zero;
    actor->f190 = zero;
    actor->f180 = zero;
    actor->f17C = zero;
    actor->f170 = zero;
    actor->f178 = zero;
    actor->f174 = zero;
    actor->f164 = zero;
    actor->f160 = zero;
    if (target) {
        func_003319A4((S_3319A4 *)target->data, (m2c_ee_v4si)(s128)0,
                      (s32)func_0057F64C, D_00635488 * 20.0f);
        target->callback = func_0057F64C;
        f32 length = D_00635488 * 20.0f;
        target->time = zero;
        f32 time;
        /* matching device: retain the clear as an input to the timer clamp. */
        __asm__("min.s %0,%1,%2" : "=f"(time) : "f"(zero), "f"(length), "m"(target->time));
        target->start = 1.5f;
        target->end = 1.5f;
        target->time = time;
        /* matching device: keep length live past both endpoint stores. */
        __asm__ volatile ("" : : "f"(length));
        /* matching device: reuse the floating zero for the value reset. */
        __asm__("swc1 %1,%0" : "=m"(target->value) : "f"(zero));
        /* matching device: delay the length store until the value is clear. */
        __asm__ volatile ("" : : "f"(length));
        target->length = length;
    }
    if (D_00697178)
        func_0033C35C(D_00697178, 1);
    self->vt = D_006B1BC0;
    actor->node->model->part->active = true;
    actor->active = false;
    func_00351358(self);
    ::operator delete(self);
}
}
