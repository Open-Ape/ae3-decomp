#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic.
   matching device: -mno-check-zero-division omits the trap on the constant divisor 3. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: the VU constant (0, 0, 0, 1). */
register Vec vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

/* Inferred from the movement vectors, animation calls and state transitions. */
struct Actor {
    u8 pad0[0x11D];
    u8 idle;
    u8 pad11E[3];
    bool held;
    u8 pad122[0xCE];
    Name name;
    s128 position;
    Vec facing, motion;
    u8 pad240[0x100];
    Vec axis, savedFacing;
    s128 savedPosition;
    Vec direction;
    u8 pad380[0x300];
    /* func_002E4D14 fills these in from the two sticks, each with its direction in the world, as the camera sees it, and
       with its plain direction. */
    Vec worldInput, input;
    Vec rightWorldInput, rightInput;
    u8 pad6C0[0x14];
    f32 speed, rightSpeed; /* how far the sticks are pushed, up to 1 */
    s32 pressedButtons, heldButtons;
    u8 pad6E4[10];
    s16 frames;
    u8 pad6F0[4];
    s32 flags;
    u8 pad6F8[8];
    s32 mode;
    u8 pad704[4];
    s32 selected;
    u8 pad70C[0x10];
    f32 timer, secondTimer, countdown;
    u8 pad728[4];
    f32 duration;
    u8 pad730[12];
    f32 ratio;
    void (*next)(Actor *);
    u8 pad744[12];
#ifndef VERSION_SCPS_15096
    f32 scale;   /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    u8 pad754[4];
#ifndef VERSION_SCPS_15096
    bool active; /* not in the Japanese version */
#endif
};

/* The two members that the Japanese version does not have: it does not scale a step, and it does not stop
   when the flag is off. */
#ifdef VERSION_SCPS_15096
static inline Vec Scaled(Actor *, Vec step) { return step; }
static inline bool IsActive(Actor *) { return true; }
#else
static inline Vec Scaled(Actor *self, Vec step) { return __builtin_mips5900_vmulf(15, step, self->scale, step); }
static inline bool IsActive(Actor *self) { return self->active; }
#endif

extern "C" {
extern f32 D_00635488;
extern s32 D_00693A4C;
extern u8 D_00698E48;
extern Name D_006FE590, D_006FE5B0, D_006FE5D0, D_006FE5F0;
extern Name D_006FE610, D_006FE630, D_006FE650, D_006FE670;
extern const char D_006FE690[], D_006FE6A0[], D_006FE6B0[];
extern Name D_006FEAA0, D_006FEAC0, D_006FEAE0, D_006FEB00, D_006FEB20;
extern Name D_006FEB40, D_006FEB60, D_006FEB80, D_006FEBA0, D_006FEBC0;
extern const char D_006FEC40[], D_006FEC50[], D_006FEC60[];
extern const char D_006FED60[], D_006FED78[], D_006FEE80[];
extern Name D_006FEDA0, D_006FEDC0, D_006FEDE0, D_006FEE00;
extern Name D_006FEE20, D_006FEE40, D_006FEE60;
extern const char D_006FEF70[], D_006FEF88[];
extern Name D_006FEFB0, D_006FEFD0, D_006FEFF0, D_006FF010;
extern Name D_006FF030, D_006FF050, D_006FF070;
extern Name D_006FF1A0, D_006FF1C0, D_006FF1E0, D_006FF200, D_006FF220;
int strcmp(const char *, const char *);
void func_00277118(void *, u32, f32);
void func_002BCA10(Actor *, Name);
void func_002BD378(Name, s32);
void func_002BD3D8(Name, s32);
void func_002DA188(Actor *);
void func_002DA7E4(Actor *);
void func_002DAEE4(Actor *);
void func_002DC7F4(Actor *);
void func_002DCCF4(Actor *);
void func_002DE5D4(Actor *);
void func_002DFC80(Actor *);
void func_002E03A4(Actor *);
void func_002E0AC4(Actor *);
void func_002E1234(Actor *);
void func_002E13EC(Actor *);
void func_002E1928(Actor *);
s32 func_002E1E20(Actor *);
s32 func_002E8BC4(Actor *);
s32 func_002E8D54(Actor *, f32, f32);
s32 func_002E9AAC(Actor *);
s32 func_002E9C90(Actor *);
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
s32 func_0036F4AC(void *);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

extern "C" void func_002DE070(Actor *self)
{
    if (self->timer == 0) {
        func_0054F6A4(self, D_006FE590, 1.0f, 0);
        self->timer += D_00635488;
        self->countdown = self->secondTimer = -1.0f;
    }
    self->flags &= ~0x80000;
    if (func_002E1E20(self))
        return;
    if (!(self->flags & 0x1000000) && (self->pressedButtons & 0x1000)) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = func_002DE5D4;
        return;
    }
    if (func_002E9AAC(self)) {
        if (!(self->flags & 0x1000000)) {
            self->flags |= 0x1000000;
            /* matching device: keep input in vf1 and the normalized result in vf2. */
            register Vec input asm("vf1") = self->input;
            self->direction = Normalize(input);
            if (Dot(self->facing, self->direction) < 0)
                self->direction = __builtin_mips5900_vmulf(15, self->direction, -1.0f, self->direction);
            if (self->flags & 0x4000000)
                self->frames = 36;
            self->secondTimer = -1.0f;
            func_002BD378(D_006FE5B0, 2);
            func_002BD378(D_006FE5D0, 0);
            func_002BCA10(self, D_006FE5F0);
        }
    } else if (self->flags & 0x1000000) {
        self->flags &= ~0x1000000;
        self->flags &= ~0x100000;
        self->flags |= 0x20;
        func_002BD3D8(D_006FE610, 0);
        func_002BD3D8(D_006FE630, 0);
        self->direction = self->facing;
        if (self->flags & 0x4000000)
            self->direction = __builtin_mips5900_vmulf(15, self->direction, -1.0f, self->direction);
        self->frames = 4;
        self->secondTimer = 2.0f;
    }
    if (!(self->flags & 0x1000000) && (D_00693A4C & 1) == 1 && (self->heldButtons & 0x1000) &&
        (self->pressedButtons & 0x8000)) {
        self->flags &= ~0x400000;
        self->flags |= 0x10;
        self->timer = 0;
        self->next = func_002E1928;
        return;
    }
    if (self->selected == 1 && self->rightSpeed >= 1.0f) {
        self->flags |= 0x80010;
        self->timer = 0;
        self->next = func_002DA188;
        return;
    }
    if (self->flags & 0x800000) {
        func_0054F6A4(self, D_006FE650, 1.0f, 0);
        self->idle = true;
        self->mode = 7;
        return;
    }
    if (self->secondTimer != 0 && self->speed > 0) {
        f32 sign = 1.0f;
        if (self->flags & 0x4000000)
            sign = -1.0f;
        func_0054F6A4(self, D_006FE670, 1.0f, 0);
        func_00277118(self, 0, self->speed * sign);
        self->countdown -= D_00635488;
        self->mode = 10;
        self->idle = false;
        if (self->countdown < 0) {
            Name names[] = {D_006FE690, D_006FE6A0, D_006FE6B0};
            int i = (func_0036F4AC(&D_00698E48) >> 4) % 3;
            func_0036252C(names[i], self->position, 64, 64, 0, 0, 0, 1.0f);
            f32 delay = ((1.0f - (self->speed <? 1.0f)) * 30.0f + 30.0f) * D_00635488;
            self->countdown = delay;
        }
    } else {
        self->mode = 7;
        /* matching device: share the integer one across the byte and mode stores. */
        register s32 idle asm("t6") = 1;
        self->idle = idle;
        if (self->flags & 0x1000000)
            self->mode = idle;
    }
}

static inline Vec UnitZ()
{
    Vec v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

typedef long long Pair __attribute__((vector_size(16)));

static inline f32 GetZ(Vec v)
{
    return GetX((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0));
}

static inline Vec SideStep(Vec facing, f32 turn)
{
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(facing, up), up, facing);
    side = __builtin_mips5900_vmulbc(8, vz, vz, 1, side);
    side = __builtin_mips5900_vmulf(15, side, -0.2f, side);
    return __builtin_mips5900_vmulf(15, side, turn, side);
}

/* matching device: keep the three names in the caller's stack frame. */
static inline __attribute__((always_inline)) void StepSound(Actor *self, f32 turn)
{
    if (turn != 0) {
        self->countdown -= D_00635488;
        if (self->countdown < 0) {
            Name names[] = {D_006FEC40, D_006FEC50, D_006FEC60};
            int i = (func_0036F4AC(&D_00698E48) >> 4) % 3;
            func_0036252C(names[i], self->position, 64, 64, 0, 0, 0, 1.0f);
            f32 delay = ((1.0f - (self->speed <? 1.0f)) * 30.0f + 30.0f) * D_00635488;
            /* matching device: keep 1.0 live through the delay calculation. */
            asm("" : : "f"(1.0f));
            self->countdown = delay;
        }
    }
}

static inline bool ShouldStop(Actor *self)
{
    return !IsActive(self) || (self->flags & 0x800000) ||
           ((self->flags & 0x20000000) && GetZ(self->input) > 0.99f) ||
           self->timer > D_00635488 * 15.0f;
}

extern "C" void func_002DF680(Actor *self)
{
    if (self->timer == 0) {
        if (Dot(self->facing, self->axis) < 0)
            self->facing = __builtin_mips5900_vmulf(15, self->facing, -1.0f, self->facing);
        func_0054F6A4(self, D_006FEAA0, 1.0f, 0);
        self->secondTimer = 0;
        self->flags &= ~0x20000000;
        self->timer += D_00635488;
        self->countdown = -1.0f;
    } else {
        self->held = true;
    }
    self->flags |= 1;
    if (func_002E1E20(self)) {
        if (Dot(self->facing, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FEAC0, 0);
        else
            func_002BD3D8(D_006FEAE0, 2);
        self->held = true;
        return;
    }
    self->savedFacing = self->facing;
    if (self->speed <= 0) {
        self->flags |= 0x20000000;
        self->timer += D_00635488;
    } else {
        self->timer = D_00635488;
    }
    if (ShouldStop(self)) {
        self->timer = 0;
        self->next = func_002E0AC4;
        self->flags |= 0x10;
        if (Dot(self->facing, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FEB00, 0);
        else
            func_002BD3D8(D_006FEB20, 1);
        self->held = true;
        return;
    }

    /* matching device: initialize the contact result before testing the dead zone. */
    s32 hit = 0;
    asm("" : "+r"(hit));
    f32 turn = GetX(self->input) * self->speed;
    if (__builtin_fabsf(turn) < 0.2f)
        turn = 0;
    self->motion = Scaled(self, SideStep(self->facing, turn));
    self->secondTimer += D_00635488;
    if (self->secondTimer > D_00635488 * 5.0f)
        hit = func_002E8BC4(self);
    if (turn > 0) {
        if (hit) {
            self->next = func_002DFC80;
            self->timer = 0;
            self->flags |= 0x10;
            func_002BD378(D_006FEB40, 2);
            return;
        }
        func_0054F6A4(self, D_006FEB60, 1.0f, 0);
        func_00277118(self, 0, turn * 1.5f);
    } else if (turn < 0) {
        if (hit) {
            self->next = func_002E03A4;
            self->timer = 0;
            self->flags |= 0x10;
            func_002BD378(D_006FEB80, 2);
            return;
        }
        func_0054F6A4(self, D_006FEBA0, 1.0f, 0);
        func_00277118(self, 0, -turn * 1.5f);
    } else {
        func_0054F6A4(self, D_006FEBC0, 1.0f, 0);
    }
    StepSound(self, turn);
    if (!func_002E8D54(self, 0.1f, 3.0f))
        self->motion = __builtin_mips5900_vmulbc(15, self->motion, vz, 1, self->motion);
}

static inline f32 ReadZAgain(Vec v)
{
    Vec z;
    /* matching device: extract Z again for the independent negative threshold. */
    asm("pcpyud %0,%1,$0" : "=r"(z) : "r"(v));
    return GetX(z);
}

static inline Vec Negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Vec PackedZ(f32 one)
{
    Words xy, zw;
    /* matching device: pack the float lanes in the EE integer registers. */
    asm("ppacw %0,%1,%1" : "=r"(xy) : "r"(0.0f));
    /* matching device: place the Z lane below the zero W lane. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(one));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline void Select(Actor *self, void (*next)(Actor *))
{
    self->savedPosition = self->position;
    self->flags |= 0x80010;
    self->next = next;
    self->held = true;
    /* matching device: leave the timer reset in the return delay slot. */
    asm("");
    self->timer = 0;
}

static inline bool CanChange(Actor *self)
{
    /* matching device: retain the change flag across the contact check. */
    register bool change asm("s2") = false;
    if (self->rightSpeed >= 1.0f && __builtin_fabsf(Dot(self->rightInput, PackedZ(1.0f))) > 0.9f &&
        func_002E8D54(self, 0.5f, 1.0f))
        change = true;
    /* matching device: test the low byte in a separate register. */
    register u8 active asm("t7") = (u8)change;
    return active;
}

template<bool positive>
static inline bool Moving(Actor *self)
{
    return (positive ? GetX(self->input) > 0 : GetX(self->input) < 0) && self->speed > 0;
}

extern "C" void func_002DFEC8(Actor *self)
{
    if (self->timer == 0) {
        self->name = Name(D_006FEDA0);
        if (self->selected)
            self->duration = func_0054F6A4(self, D_006FEDC0, 1.0f, D_00635488 * 18.0f);
        else
            self->duration = func_0054F6A4(self, D_006FEDE0, 1.0f, D_00635488 * 18.0f);
        self->duration -= D_00635488 * 21.0f;
        self->held = false;
        self->flags &= ~0x80000;
    }
    if (!strcmp((char *)&self->name, D_006FED60) && !self->selected)
        func_0054F6A4(self, D_006FEE00, 1.0f, self->timer + D_00635488 * 18.0f);
    else if (!strcmp((char *)&self->name, D_006FED78) && self->selected)
        func_0054F6A4(self, D_006FEE20, 1.0f, self->timer + D_00635488 * 18.0f);
    self->flags |= 0x23;
    if (func_002E1E20(self)) {
        if (Dot(self->facing, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FEE40, 0);
        else
            func_002BD3D8(D_006FEE60, 2);
        return;
    }

    self->ratio = self->timer / self->duration - 1.0f;
    self->timer += D_00635488;
    if (self->timer >= D_00635488 * 5.0f && self->timer < D_00635488 * 6.0f)
        func_0036252C(Name(D_006FEE80), self->position, 64, 64, 0, 0, 0, 1.0f);
    if (self->timer >= D_00635488 * 2.0f && self->timer < D_00635488 * 3.0f && Moving<true>(self)) {
        self->timer -= D_00635488;
        func_00277118(self, 0, 0);
        if (CanChange(self)) {
            if (self->selected == 1) {
                Select(self, func_002DA7E4);
                return;
            }
            if (self->selected == 2) {
                Select(self, func_002DC7F4);
                return;
            }
        }
    } else {
        func_00277118(self, 0, 1.0f);
    }
    if (self->timer >= self->duration) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = func_002DF680;
    }
}

extern "C" void func_002E05E8(Actor *self)
{
    if (self->timer == 0) {
        self->name = Name(D_006FEFB0);
        if (self->selected)
            self->duration = func_0054F6A4(self, D_006FEFD0, 1.0f, D_00635488 * 18.0f);
        else
            self->duration = func_0054F6A4(self, D_006FEFF0, 1.0f, D_00635488 * 18.0f);
        self->duration -= D_00635488 * 21.0f;
        self->held = false;
        self->flags &= ~0x80000;
    }
    if (!strcmp((char *)&self->name, D_006FEF70) && !self->selected)
        func_0054F6A4(self, D_006FF010, 1.0f, self->timer + D_00635488 * 18.0f);
    else if (!strcmp((char *)&self->name, D_006FEF88) && self->selected)
        func_0054F6A4(self, D_006FF030, 1.0f, self->timer + D_00635488 * 18.0f);
    self->flags |= 0x23;
    if (func_002E1E20(self)) {
        if (Dot(self->facing, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FF050, 0);
        else
            func_002BD3D8(D_006FF070, 2);
        return;
    }

    self->ratio = 1.0f - self->timer / self->duration;
    self->timer += D_00635488;
    if (self->timer >= D_00635488 * 5.0f && self->timer < D_00635488 * 6.0f)
        func_0036252C(Name(D_006FEE80), self->position, 64, 64, 0, 0, 0, 1.0f);
    if (self->timer >= D_00635488 * 2.0f && self->timer < D_00635488 * 3.0f && Moving<false>(self)) {
        self->timer -= D_00635488;
        func_00277118(self, 0, 0);
        if (CanChange(self)) {
            if (self->selected == 1) {
                Select(self, func_002DAEE4);
                return;
            }
            if (self->selected == 2) {
                Select(self, func_002DCCF4);
                return;
            }
        }
    } else {
        func_00277118(self, 0, 1.0f);
    }
    if (self->timer >= self->duration) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = func_002DF680;
    }
}

extern "C" void func_002E0E2C(Actor *self)
{
    if (self->timer == 0) {
        func_0054F6A4(self, D_006FF1A0, 1.0f, 0);
        self->timer += D_00635488;
        self->flags &= ~0x08000000;
        self->countdown = -1.0f;
    }
    self->flags |= 0x4221;
    self->mode = 7;
    self->savedFacing = Negate(self->facing);
    if (func_002E1E20(self))
        return;
    if (self->flags & 0x800000) {
        func_0054F6A4(self, D_006FF1C0, 1.0f, 0);
        return;
    }
    if (self->speed >= 1.0f) {
        if (GetZ(self->input) > 0.89f) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002E13EC;
            return;
        }
        /* matching device: retain the byte across the collision test in s0. */
        register bool ok asm("s0") = false;
        if (ReadZAgain(self->input) < -0.89f && func_002E9C90(self) >= 0)
            ok = true;
        if ((u8)ok) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002E1234;
            return;
        }
        /* matching device: keep the masked test separate from the saved byte. */
        asm("" : : "r"(ok));
    }

    f32 turn = GetX(self->input) * self->speed;
    self->motion = Scaled(self, SideStep(Negate(self->facing), turn));
    if (turn > 0.1f) {
        func_0054F6A4(self, D_006FF1E0, 1.0f, 0);
        func_00277118(self, 0, turn);
    } else if (turn < -0.1f) {
        func_0054F6A4(self, D_006FF200, 1.0f, 0);
        func_00277118(self, 0, -turn);
    } else {
        func_0054F6A4(self, D_006FF220, 1.0f, 0);
    }
    StepSound(self, turn);
}
