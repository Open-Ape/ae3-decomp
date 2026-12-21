#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

namespace {
struct Matrix {
    s128 row[4];
};

/* Field roles inferred from the state transitions and the damage call. */
struct Actor {
    u8 pad[0x210];
    s128 position;
    v4sf direction;
    u8 pad230[0x4C4];
    u32 flags;
    u32 pad6F8, status;
    s32 mode, pad704, selected, health;
    s32 pad710, pending;
    u8 active;
    f32 timer;
    u8 pad720[0x20];
    void (*next)(Actor *);
    u8 pad744[8];
    f32 damage;
};
}

extern "C" {
extern Name D_006FF520, D_006FF540, D_006FF560;
extern const char D_006FF580[], D_006FF598[], D_006FF5B0[], D_006FF5B8[];
extern const char D_006FF5C0[], D_006FF5D8[];
void func_0054F7A4(Actor *, s32);
int func_0036252C(const Name &, s128, int, int, int, int, int, f32);
char *func_002BEFBC();
void func_00208260(int);
s32 func_0028FA34(s32, const Name &, f32, f32) throw();
Matrix func_00277E6C(Actor *, const Name &);
void func_002BD3D8(Name, s32);
void func_002E2858(Actor *);
void func_002E28F4(Actor *);
void func_002E2DC4(Actor *);
void func_002E2FFC(Actor *);
void func_002E270C(Actor *);
void func_002E254C(Actor *);
void func_002E262C(Actor *);
void func_002E22C0(Actor *);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

static inline void ChangeState(Actor *self, void (*next)(Actor *))
{
    self->flags |= 0x10;
    self->next = next;
    self->timer = 0;
}

extern "C" s32 func_002E1E20(Actor *self)
{
    self->flags &= ~0x10000;
    if (!(self->flags & 0x200000))
        return 0;
    if (self->damage > 0.0f) {
        if (!(self->status & 2)) {
            int amount = (int)(self->damage + 0.001f);
            if (amount > 2)
                amount = 2;
            func_0054F7A4(self, -amount);
        }
        if (self->damage >= 2.0f) {
            func_0036252C(Name(D_006FF580), self->position, 64, 64, 0, 0, 0, 1.0f);
            func_0036252C(Name(D_006FF598), self->position, 64, 64, 0, 0, 0, 1.0f);
        } else {
            func_0036252C(Name(D_006FF5C0), self->position, 64, 64, 0, 0, 0, 1.0f);
            func_0036252C(Name(D_006FF5D8), self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (!self->health) {
            if (self->flags & 0x1000000)
                ChangeState(self, func_002E2858);
            else
                ChangeState(self, func_002E28F4);
            self->mode = 15;
            func_002BEFBC();
            func_00208260(0);
            func_0028FA34(0, Name(D_006FF5B8), 1.0f, 1.0f);
            return 1;
        }
        func_0028FA34(0, Name(D_006FF5B0), 1.0f, 1.0f);
    }
    if (self->pending > 0) {
        if (self->flags & 0x1000000) {
            self->pending = -1;
            return 0;
        }
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->next = func_002E2DC4;
        self->timer = 0;
    } else if (self->active) {
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->next = func_002E2FFC;
        self->timer = 0;
        self->mode = 28;
    } else if (self->flags & 0x400000) {
        if (self->damage > 1.0f && !(self->flags & 0x1000000)) {
            self->flags &= ~0x400000;
            self->next = func_002E270C;
            self->timer = 0;
            self->flags |= 0x10;
        } else {
            ChangeState(self, func_002E254C);
        }
    } else if (self->flags & 0x4000) {
        ChangeState(self, func_002E262C);
    } else if (self->flags & 2) {
        if (self->selected) {
            Matrix m = func_00277E6C(self, Name(D_006FF520));
            self->position = m.row[3];
        }
        if (Dot(self->direction, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FF540, 0);
        else
            func_002BD3D8(D_006FF560, 2);
        self->next = func_002E22C0;
        self->timer = 0;
        self->flags |= 0x10;
    } else if ((bool)(self->flags & 1)) {
        ChangeState(self, func_002E22C0);
    } else if (self->flags & 0x2000) {
        self->flags &= ~0x8000000;
        self->next = func_002E22C0;
        self->timer = 0;
        self->flags |= 0x10;
    } else {
        if (self->damage > 1.0f)
            ChangeState(self, func_002E270C);
        else
            ChangeState(self, func_002E22C0);
        self->flags &= ~0x8000000;
    }
    return 1;
}
