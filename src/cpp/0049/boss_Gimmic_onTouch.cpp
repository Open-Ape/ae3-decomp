#include "common.h"

struct Vec4;
struct Lane {
    Vec4 *p;
#ifdef VERSION_SCPS_15096
    /* matching device: keep each lane reference in a separate temporary. */
    const s32 index;
#else
    s32 index;
#endif
    Lane(Vec4 *v, s32 i) : p(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 lane;
    /* matching device: preserve the idle slots and extract a lane with the EE shift register. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(lane) : "r"(index * 4), "r"(p->q));
    f32 value;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(lane));
    return value;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

/* matching device: pass the lane by reference to preserve the temporary pair. */
inline void Set(const Lane &ref, f32 v)
{
    ref.p->q = func_0044BD80(ref.p->q, ref.index, v);
}

/* The limit and difference use the x coordinate of the vector at 0xF0. */
struct boss_Gimmic {
    u8 pad[0x4C];
    u32 state;
    u8 gap[0xA0];
    Vec4 pos;
#ifdef VERSION_SCPS_15096
    u8 gap100[0x30];
    struct Owner *owner;
#else
    u8 gap100[0x34];
#endif
    bool active;
    u8 gap135[7];
    f32 limit, difference;
    bool enabled() const { return state < 2; }
};

extern "C" {
s128 func_00108830();
s32 isPlayer(void *);

#ifdef VERSION_SCPS_15096
struct Owner {
    u8 gap0[0x58];
    s32 kind;
    u8 gap5C[0x84];
    void *model;
    u8 gapE4[12];
    Vec4 pos, direction;
    u8 gap110[0x28];
    void *target;
};

extern const char D_006C2FC8[];
void func_001043E8(void *, s32, u8);
void func_0010EFE0(void *, const char *);
u128 func_0044BD3C(f32, f32, f32, f32);

void boss_Gimmic_onTouch(boss_Gimmic *p, void *arg)
{
    if (p->enabled() && isPlayer(arg)) {
        const Lane &current = p->pos[0];
        s32 one = 1;
        p->active = true;
        /* matching device: initialize the flag before testing the lane and narrow at the branch. */
        s32 below = one;
        if (!(current < p->limit))
            below = 0;
        if ((u8)below) {
            Vec4 other;
            other.q = (u128)func_00108830();
            const Lane &target = other[0];
            f32 x = target + 25.0f;
            const Lane &to = p->pos[0];
            Set(to, x);
        }
        const Lane &updated = p->pos[0];
        s32 above = p->limit < updated;
        if ((u8)above) {
            const Lane &to = p->pos[0];
            Set(to, p->limit);
            func_001043E8(p, 3, 1);
            Owner *owner = p->owner;
            if (owner) {
                if (owner->kind != 10)
                    func_001043E8(owner->target, 2, 1);
                else {
                    owner->direction.q = func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f);
                    owner->pos.q = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
                    func_0010EFE0(owner->model, D_006C2FC8);
                    func_0010EFE0(owner->model, D_006C2FC8);
                    func_001043E8(owner, 14, 1);
                }
            }
        }
    }
}
#else
void boss_Gimmic_onTouch(boss_Gimmic *p, void *arg)
{
    if (p->enabled() && isPlayer(arg)) {
        const Lane &current = p->pos[0];
        p->active = true;
        /* matching device: narrow the comparison result only at the branch. */
        s32 below = current < p->limit;
        if ((u8)below) {
            Vec4 other;
            other.q = (u128)func_00108830();
            const Lane &target = other[0];
            f32 x = target + 25.0f;
            const Lane &from = p->pos[0];
            p->difference = x - from;
            const Lane &to = p->pos[0];
            Set(to, x);
        }
    }
}
#endif
}
