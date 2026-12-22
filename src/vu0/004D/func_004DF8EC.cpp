/* Moves the camera point towards its target in the scripted stages and passes the view on. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
/* matching device: vf0 supplies (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vec4;

/* A lane of a vector: the read shifts it down, the write goes through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

struct Task {
    struct VTable { void *slot0; void (*finish)(Task *); } *vt;
};

/* Offsets follow the accesses here. */
struct Camera {
    u8 pad000[0x744];
    f32 duration;
    u8 pad748[8];
    Vec4 position;
    u128 focus;
    Vec4 goal;
    u8 pad780[0x10];
    Vec4 step;

    bool passed(s32 i);
};

extern "C" {
extern f32 D_00635484;
extern void *D_0064943C;
s32 func_0025B1E0(Task *);
void func_0025B284(Task *, s32);
void func_0025B2AC(Task *);
void func_002540E4(void *, u128, u128, u128, f32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
}

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: retain the EE shift latency and shift the lane down. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

/* Has this lane moved past the goal? */
inline bool Camera::passed(s32 i)
{
    return (step[i] > 0.0f && position[i] > goal[i]) || (step[i] < 0.0f && position[i] < goal[i]);
}

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

static inline Vec down()
{
    Vec up, v;
    /* The two masks overwrite all four lanes. */
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    v = __builtin_mips5900_vsub(15, unit, unit, up);
    return __builtin_mips5900_vsub(15, v, up, v);
}

static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

extern "C" void func_004DF8EC(Camera *self, Task *task)
{
    switch (func_0025B1E0(task)) {
    case 0:
        break;
    case 1:
        if (self->duration == 0.0f) {
            self->position.q = self->goal.q;
            func_0025B284(task, 0);
        } else {
            Vec way = __builtin_mips5900_vsub(15, (Vec)self->goal.q, (Vec)self->position.q, unit);
            way = scale(way, 1.0f);
            way = scale(way, 1.0f / (D_00635484 * self->duration));
            self->step.q = (u128)way;
            func_0025B2AC(task);
        }
        break;
    case 2:
        self->position.q = (u128)__builtin_mips5900_vadd(15, (Vec)self->position.q, (Vec)self->step.q, unit);
        for (s32 i = 0; i < 3; i++) {
            if (self->passed(i)) {
                const ElemRef &dst = self->position[i];
                const ElemRef &src = self->goal[i];
                dst = func_0044BD5C(src.p->q, src.i);
            }
        }
        if (equal(self->position.q, self->goal.q))
            func_0025B284(task, 0);
        break;
    case 3:
        if (task)
            task->vt->finish(task);
        break;
    }
    Vec below = down();
    u128 to = self->focus;
    u128 at = self->position.q;
    func_002540E4(D_0064943C, at, to, (u128)below, 0.0f);
}
