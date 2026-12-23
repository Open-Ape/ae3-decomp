#include "common.h"
#include "m2c_ee_packed.h"

typedef f32 Vec __attribute__((vector_size(16)));
extern "C" u128 func_0044BD80(u128, s32, f32);
struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

static inline s32 Equal(m2c_ee_v4si a, m2c_ee_v4si b)
{
    m2c_ee_v4si bits = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name {
    m2c_ee_v4si lo, hi;
    bool operator==(const Name &other) const {
        return Equal(lo, other.lo) && Equal(hi, other.hi);
    }
};

/* Inferred from state dispatch, vector updates and elapsed time. */
struct boss_Yellow {
    u8 gap[0x58];
    s32 state, previous, step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 blocked;
    u8 gap79[0x67];
    void *model;
    Vec4 position;
    Vec direction;
    u8 gap110[0x10];
    f32 dt;
    u8 gap124[4];
    u8 first[4], second[0x18];
    void *child;
    u8 enabled;
    u8 gap149[3];
    f32 elapsed;
    u8 gap150[0x10];
    u8 triggered;
    u8 gap161[0x5F];
    u8 gauge[0x2B0], indicator[0x21A0];
    Vec offset;
    u8 gap2620[0x54];
    f32 value;
    u8 gap2678[4];
    f32 maximum;
    u8 gap2680[0x10];
    u8 track[0x40], panel[0x20], control[0x6C0], effect[1];
};

extern "C" {
extern const char D_006C2F60[], D_006C3128[];
void func_001043E8(boss_Yellow *, s32, u8);
Vec4 func_00108830();
void func_00108990(const char *, f32);
Name func_001089CC();
void func_00108A08(f32);
void func_001095BC(void *, s32, Vec, boss_Yellow *, s32, f32);
void func_0010A474(void *, void *);
void func_0010ACF0(void *, f32);
void func_0010B020(void *);
void func_0010B244(void *, void *);
void func_0010E974(void *);
void func_002464D0(void *);
void func_002782D0(void *);
Name Octaword_fromText(const char *);
void func_00495B70(boss_Yellow *);
s32 func_004962E8(boss_Yellow *);
void func_00491BCC(boss_Yellow *);
void func_004933EC(boss_Yellow *);
void func_00491DE0(boss_Yellow *);
void func_00492428(boss_Yellow *);
void func_00492F64(boss_Yellow *);
void func_00493BA4(boss_Yellow *);
void func_004948A4(boss_Yellow *);
void func_00494994(boss_Yellow *);
void func_00494A6C(boss_Yellow *);
void func_00494D74(boss_Yellow *);
void func_00494F28(boss_Yellow *);
void func_00495200(boss_Yellow *);
void func_004953F4(boss_Yellow *);
void func_00495748(boss_Yellow *);
void func_00495814(boss_Yellow *);

/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic.
   --param max-pending-list-length=2 puts the two index stores in branch delay slots. */
void boss_Yellow_doUpdate(boss_Yellow *p)
{
    if (p->child)
        func_0010E974(p->child);
    func_0010A474(p->panel, p->first);
    func_0010B244(p->control, p->second);
    p->elapsed += p->dt;
    if (func_004962E8(p)) {
        Vec pos = (Vec)p->position.q;
        p->position.q = (u128)__builtin_mips5900_vadd(15, pos, p->offset, pos);
    }
    if (p->enabled) {
        Vec dir = p->direction;
        f32 distance;
        /* matching device: share the scalar in a GPR between the VU0 multiply and the call. */
        asm("" : "=r"(distance) : "0"(10.0f));
        Vec scaled = __builtin_mips5900_vmulbc(15, dir, __builtin_mips5900_vpromotef(distance), 1, dir);
        Vec pos = (Vec)p->position.q;
        pos = __builtin_mips5900_vadd(15, pos, scaled, pos);
        /* matching device: construct the low pair first so the high pair stays in t5. */
        s128 xy = m2c_ee_ppacw_bits(15.0f, 0.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
        Vec up = (Vec)m2c_ee_ppacw(zw, xy);
        func_001095BC(p->effect, 4, __builtin_mips5900_vadd(15, pos, up, pos), p, -1, distance);
    }
    switch (p->state) {
    case 0: break;
    case 1: {
        s32 step = -1;
        if (!p->blocked && !(p->timer > 0.0f))
            step = p->step;
        if (step == 0)
            func_00495B70(p);
        break;
    }
    case 2: func_00491BCC(p); break;
    case 3: func_004933EC(p); break;
    case 4: func_00491DE0(p); break;
    case 5: func_00492428(p); break;
    case 6: func_00492F64(p); break;
    case 7: func_00493BA4(p); break;
    case 8: func_004948A4(p); break;
    case 9: func_00494994(p); break;
    case 10: func_00494A6C(p); break;
    case 11: func_00494D74(p); break;
    case 12: func_00494F28(p); break;
    case 13: func_00495200(p); break;
    case 14: func_004953F4(p); break;
    case 15:
        p->position.q = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        func_001043E8(p, 7, 1);
        break;
    case 16: func_00495748(p); break;
    case 17: func_00495814(p); break;
    }

    if (!p->triggered) {
        if (p->state != 7 && func_00108830()[1] < 10.0f) {
            func_00108990(D_006C2F60, 1.0f);
            p->triggered = 1;
        }
        if (func_00108830()[0] < -180.0f && func_001089CC() == Octaword_fromText(D_006C3128))
            func_00108A08(3.0f);
    }
    if (p->position[1] != 0.0f && p->state != 4 && p->state != 7)
        p->position[1] = 0.0f;
    func_002464D0(p->track);
    func_002782D0(p->model);
    func_0010ACF0(p->gauge, p->value / p->maximum);
    func_0010B020(p->indicator);
}
}
