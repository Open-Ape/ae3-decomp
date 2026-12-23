#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the duplicate check, the five-quadword copy and the damage calculation. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind, id;
};
struct History {
    Hit entry[8];
    s32 next;
};
/* matching device: -mvu0-use-vf1-vf31 gives access to the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct boss_Red {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x8];
    s32 state;
    u8 gap5C[0x1F];
    u8 active;
    f32 delay;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[0xC];
    Vec position;
    s128 direction;
    u8 gap110[0x8C];
    s32 value;
    bool flagA, flagB;
    u8 gap1A2[0x44E];
    u8 *effects;
    u8 gap5F4[0x10];
    f32 duration;
    u8 gap608[0x8];
    Vec moveDir;
    s128 offset;
    u8 gap630[0x40];
    f32 power;
    u8 gap674[0x10];
    f32 current, base;
    u8 gap68C[0x1B4];
    History hits;
    void *table;
    u8 gapAD4[0x8AC];
    u8 meter[9];
    bool first, second;
    u8 gap138B[0x19];
    bool trigger, conditional, moving, blocked;
    f32 total;
    u8 gap13AC[0x4];
    s32 count;
};

extern "C" {
extern s32 D_0064991C;
extern const char D_006BE5E8[];
extern const s128 D_006BF0B0;
bool func_00108AB8();
/* matching device: caller types; the matched definition is "s32 func_0044BE58(s32 arg0, void *arg1)". */
s32 func_0044BE58(History *, Hit *);
void func_001043E8(void *, s32, u8);
/* matching device: caller types; the matched definition is "f32 func_001062DC(v4sf a)". */
f32 func_001062DC(s128);
/* matching device: caller types; the matched definition is "s128 func_00108830(void)". */
Vec4 func_00108830();
void func_0010A204();
void func_0010A590(void *, f32);
/* matching device: caller types; the matched definition is "void func_0010CD14(void **arg0)". */
void func_0010CD14(void *);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
void func_0010EFE0(void *, const char *);
s32 func_00112CC4();
/* matching device: caller types; the matched definition is "s32 func_00208CE8(void *arg0, void *arg1)". */
s32 func_00208CE8(void *, Hit *);
/* matching device: caller types; the matched definition is "s32 func_002216C0(s128 *self)". */
s32 func_002216C0(void *);
/* matching device: the actor stays in a0 for this call; the matched definition declares no arguments. */
void func_004750D8(boss_Red *);
}

static inline bool enabled(boss_Red *p)
{
    return p->mode < 2;
}

static inline bool ready(boss_Red *p)
{
    return p->active && p->delay <= 0.0f;
}

static inline bool reduce(boss_Red *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

static inline Vec horizontal(s128 direction)
{
    s128 xy;
    /* matching device: insert a zero in the Y lane before normalizing. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(direction));
    Vec v = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(direction, direction), xy);
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    return __builtin_mips5900_vmulf(15, v, inv, sum);
}

static inline void startEffect(boss_Red *p)
{
    /* matching device: pack the vertical offset as four scalar lanes. */
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 0.0f);
    Vec raised = __builtin_mips5900_vadd(15, p->position, up, p->position);
    func_0010D080(p->effects + 0x460, (s128)raised);
    func_0010D0BC(p->effects + 0x460, (s128)p->direction);
    func_0010CD14(p->effects + 0x460);
}

static inline void move(boss_Red *p, Hit *hit, f32 power)
{
    f32 duration = 0.5f;
    Vec direction = horizontal(hit->direction);
    p->power = power;
    p->offset = 0;
    p->duration = duration;
    p->moveDir = direction;
}

static inline void recoil(boss_Red *p, Hit *hit)
{
    func_001043E8(p, 16, 1);
    f32 strength = hit->amount * 4.0f;
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    Vec reverse = __builtin_mips5900_vsub(15, zero, (Vec)hit->direction, zero);
    p->flagB = 0;
    p->flagA = 0;
    p->moving = 0;
    p->direction = (s128)reverse;
    move(p, hit, strength);
}

extern "C" s32 boss_Red_onHit(boss_Red *p, void *source, s32, Hit *hit)
{
    if (!func_00108AB8())
        return 0;
    if (!enabled(p))
        return 0;
    /* matching device: compare the packed kind in all four lanes. */
    if (m2c_ee_eq128(hit->kind, D_006BF0B0))
        return 2;
    if (!ready(p))
        return 0;
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;

    if (p->trigger || (p->conditional && func_002216C0(source))) {
        func_001043E8(p, 15, 1);
        startEffect(p);
        func_0010CD14(p->effects + 0x1B30);
        return func_002216C0(source) ? 3 : 2;
    }
    if (p->moving && !p->blocked) {
        p->total += hit->amount;
        startEffect(p);
        if (p->state == 15)
            func_0010EFE0(p->model, D_006BE5E8);
        if (D_0064991C == 5) {
            if (p->count > 0) {
                func_0010CD14(p->effects + 0x1BB0);
                recoil(p, hit);
            }
            p->count++;
        } else if (hit->amount > 10.0f && !func_002216C0(source)) {
            recoil(p, hit);
        } else {
            func_0010CD14(p->effects + 0x1B30);
        }
        if (func_00108830()[1] >= 5.0f) {
            if (func_001062DC((s128)p->position) <= 40.0f)
                func_001043E8(p, 6, 1);
        } else {
            move(p, hit, hit->amount);
        }
        return 2;
    }

    if (p->state != 19) {
        if (p->state == 20)
            return 1;
        func_00208CE8(p->table, hit);
        f32 amount = hit->amount;
        func_0010A590(p->meter, amount);
        if (!reduce(p, amount))
            return 1;
        if (p->current < 0.0f) {
            p->first = 0;
            p->second = 0;
            p->value = 0;
            func_0010A204();
            if (func_00112CC4() == 2)
                func_001043E8(p, 2, 1);
            else
                func_001043E8(p, 18, 1);
            func_004750D8(p);
        }
    }
    return 1;
}
