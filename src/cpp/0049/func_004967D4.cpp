#include "common.h"

struct Vec4;

/* A lane reference keeps the vector pointer and the lane index in its own stack slot. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

/* matching device: the game's lane read (nop x3, mtsab, qfsrv, sll). */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

/* Offsets inferred from the accesses. */
struct State {
    u8 pad0[0x58];
    s32 kind;
    u8 pad5C[0x84];
    s32 model;
    u8 padE4[0xC];
    Vec4 pos;
    Vec4 dir;
    u8 pad110[0x20];
    State *owner;
    u8 pad134[0x4];
    f32 low;
    f32 high;
    f32 speed;
};

/* The same words at 0x138 hold a pointer in the owner. */
struct Owner {
    u8 pad0[0x58];
    s32 kind;
    u8 pad5C[0x84];
    s32 model;
    u8 padE4[0xC];
    Vec4 pos;
    Vec4 dir;
    u8 pad110[0x28];
    State *target;
};

extern "C" {
extern const char D_006C2FC8[];
void func_001043E8(void *, s32, u8);
/* matching device: the definition takes a pointer first; the caller passes the word it holds. */
void func_0010EFE0(s32, const char *);
u128 func_0044BD3C(f32, f32, f32, f32);

void func_004967D4(State *self)
{
    if (self->pos[0] > -15.0f) {
        self->pos[0] = self->speed + self->pos[0];
        if (self->pos[0] > self->high) {
            self->pos[0] = self->high;
            func_001043E8(self, 3, 1);
            Owner *owner = (Owner *)self->owner;
            if (owner) {
                if (owner->kind != 10)
                    func_001043E8(owner->target, 2, 1);
                else {
                    owner->dir.q = func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f);
                    owner->pos.q = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
                    func_0010EFE0(owner->model, D_006C2FC8);
                    func_0010EFE0(owner->model, D_006C2FC8);
                    func_001043E8(owner, 14, 1);
                }
            }
        }
    } else if (self->pos[0] > self->low)
        self->pos[0] = self->pos[0] - 0.5f;
    else
        self->pos[0] = self->low;
}
}
