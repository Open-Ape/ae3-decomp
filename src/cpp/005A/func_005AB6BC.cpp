#include "common.h"
#include "m2c_macros.h"

/* Layout inferred from the name constructor and the paired state stores. */
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct State { void *handler, *adjustment; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

#include "m2c_ee_packed.h"

/* Field names are inferred from the two records passed to the action factories. */
struct Arc { f32 distance, limit; s32 type; f32 speed, height; };
struct Aim { s128 position, direction; s32 type; f32 range, angle, speed; };

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(void *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(void *);
void func_00344798(void *);
void func_0033E2AC(void *, s32);
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(s128);
s32 func_00350988();
void *func_00333AF4(s32, s32);
s32 func_00336254(s32, s32, s32, s32, s32, s32, s32);
void func_00351324(s32 *, s32);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
extern f32 D_00635484;
extern void *D_00697CF4;
extern const State D_00710C28;
extern const char D_00710C30[], D_00710C38[];
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

extern "C" s32 func_005AB6BC(void *self)
{
    Name name;
    Params params;
    Arc arc;
    Aim aim;
    /* matching device: retain the common type for the two launch records. */
    register s32 type asm("s6") = 8;
    __asm__("" : "+r"(type));
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    M2C_FIELD(body, s32 *, 0x48C) = 0x1060;
    M2C_FIELD(body, s32 *, 0x840) = 35;
    func_00344798(body);
    func_0033E2AC(body, 6);

    s128 v = m2c_ee_vec4_bits(0.0f, 12.0f, 0.0f, 0.0f);
    s128 flat = func_0047DACC(v, 0.0f);
    M2C_FIELD(body, s128 *, 0x220) = M2C_FIELD(body, s128 *, 0x230) = M2C_FIELD(body, s128 *, 0x210) = flat;
    M2C_FIELD(body, f32 *, 0x200) = M2C_FIELD(body, f32 *, 0x204) = 0.0f;
    f32 speed = func_0044C3A8(v);
    f32 scale = D_00635484;
    f32 startFrame = 27.0f;
    M2C_FIELD(body, f32 *, 0x250) = M2C_FIELD(body, f32 *, 0x254) = M2C_FIELD(body, f32 *, 0x24C) = speed;
    M2C_FIELD(body, f32 *, 0x240) = M2C_FIELD(body, f32 *, 0x244) = 0.0f;
    M2C_FIELD(self, s32 *, 0x60) = (s32)(scale * 12.499998f * 0.016666666f);
    M2C_FIELD(self, s32 *, 0x64) = (s32)(scale * 8.499998f * 0.016666666f);
    M2C_FIELD(self, f32 *, 0x68) = 30.543257f;
    func_0031AE0C(&params, 0.2f, startFrame, 29.0f);
    func_00350F54((s32)&name, (s32)D_00710C30, &params);
    Node *node = func_0031AF8C(func_00344DA0(body), &name, 2, 1.0f);
    node->part->enabled = 1;
    if (!func_00350988()) {
        s32 kind = M2C_FIELD(M2C_FIELD(body, void **, 4), s32 *, 0x10);
        if (kind == 1) {
            f32 height = M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x40);
            arc.distance = 28.4f;
            arc.limit = 99.0f;
            arc.type = type;
            arc.speed = 5.0f;
            arc.height = height;
            func_00351324((s32 *)self, (s32)func_00333AF4((s32)body, (s32)&arc));
            M2C_FIELD(self, bool *, 0x6C) = true;
            M2C_FIELD(self, s32 *, 0x60) = (s32)(D_00635484 * 19.499998f * 0.016666666f);
            M2C_FIELD(self, f32 *, 0x68) = 40.142567f;
        } else if (kind == 2) {
            s128 direction = M2C_FIELD(body, s128 *, 0xE0);
            M2C_FIELD(self, bool *, 0x6D) = true;
            aim.position = SetY(M2C_FIELD(body, s128 *, 0x20), M2C_FIELD(body, f32 *, 0x5C));
            aim.direction = direction;
            aim.type = type;
            aim.range = 20.0f;
            aim.angle = 0.6108651f;
            aim.speed = 25.0f;
            s32 frames = (s32)(D_00635484 * 17.499998f * 0.016666666f);
            func_00351324((s32 *)self, func_00336254((s32)body, (s32)&aim, 1, 17, frames, 0, 4));
        }
    }
    func_003497A8(body + 0x3D0, 4);
    func_00349B50(body + 0x3D0, D_00710C38);
    void *handler = D_00710C28.handler;
    void *adjustment = D_00710C28.adjustment;
    M2C_FIELD(self, void **, 0x2C) = handler;
    M2C_FIELD(self, void **, 0x30) = adjustment;
    return func_00351218(self);
}
