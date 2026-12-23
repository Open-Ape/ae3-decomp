#include "game/entity/boss_bossBase.h"
#include "game/entity/boss_Drag.h"
#include "m2c_ee_packed.h"

typedef f32 Vec __attribute__((vector_size(16)));
struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
    u8 pad[8];
    operator f32() const;
};

struct Vec4 {
    u128 q;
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

struct Matrix { s128 row[4]; };
/* boss_bossBase::getWorldMatrix as a plain function that writes to a given place. */
struct boss_Dragon;
typedef void (*GetWorldMatrix)(Matrix *, boss_Dragon *);
struct Part { u8 gap[0x130]; Matrix transform; };
struct Choices { const char *items[4]; };

/* Layout inferred from the state checks, matrix transfers and timers. */
struct boss_Dragon : boss_bossBase {
    u8 field124[4], field128[0xC];
    f32 elapsed;
    u8 gap138[0x68];
    Part *left, *right, *middle, *last;
    u8 gap1B0[0x2010], field21C0[0x1D0];
    f32 value;
    u8 gap2394[4];
    f32 maximum;
    u8 gap239C[0x14], field23B0[0x40], field23F0[0x2D4], field26C4[1];

    boss_Dragon();
};

extern "C" {
extern const char D_006C28D0[], D_006C28E8[], D_006C2900[], D_006C2908[];
extern const Choices D_006C28C0;
extern u8 D_00698E48[], D_00631690;
extern s32 D_0072C780, D_0072C788;
extern f32 D_0072C78C;
Vec4 func_00108830();
Entity *getPlayer();
void boss_Drag_construct(boss_Drag *, Entity *, s32, f32);
void func_0010A474(void *, void *);
void func_0010B244(void *, void *);
void *func_0010F894(void *);
void func_00105710(Matrix *, void *, const char *);
void func_00108990(const char *, f32);
void func_00104470(boss_Dragon *, s32);
void func_001043E8(boss_Dragon *, s32, s32);
s32 func_0036F508(void *, s32, s32);
void Octaword_fromText(Name *, const char *);
s128 func_00359D08();
void func_00165578(void *, const Name *, s128);
void func_0010CD14(void *);
void func_002464D0(void *);
void func_0026B1E0(void *, const Name *, s32, s128);
void func_001089CC(Name *);
void func_00108A08(f32);
void func_00489A18(boss_Dragon *);
void func_00489D44(boss_Dragon *);
void func_00489F20(boss_Dragon *);
void boss_Laser_006A5530_create(boss_Dragon *);
void func_0048A994(boss_Dragon *);
void func_0048ABAC(boss_Dragon *);
void func_0048AE20(boss_Dragon *);
void func_0048AFE0(boss_Dragon *);
void func_0048B294(boss_Dragon *);
void func_0048B3A4(boss_Dragon *);
void func_0048B4B4(boss_Dragon *);
void func_0048B720(boss_Dragon *);
void func_0048B984(boss_Dragon *);
void func_0048BBC0(boss_Dragon *);
void func_0048BD84(boss_Dragon *);
}

static inline void Set(Part *part, Matrix &tmp, const Matrix &m)
{
    tmp = m;
    part->transform = tmp;
}

/* matching device: -mvu0-use-vf1-vf31 enables the vector translation. */
extern "C" void boss_Dragon_doUpdate(boss_Dragon *p)
{
    ElemRef check, measure;
    Matrix left, right, tmp;
    Choices choices;
    u8 result[16];
    Name effect, name, other;
    Vec4 first, second;
    Vec origin;

    first = func_00108830();
    check.p = &first;
    check.i = 2;
    if (check < 300.0f) {
        second = func_00108830();
        measure.p = &second;
        measure.i = 2;
        f32 distance = 300.0f - measure;
        boss_Drag *o = (boss_Drag *)operator new(sizeof(boss_Drag));
        boss_Drag_construct(o, getPlayer(), 0, 0.2f);
        *(s128 *)&o->velocity = m2c_ee_vec4_bits(0.0f, 0.0f, distance + distance + 10.0f, 0.0f);
    }
    func_0010A474(p->field23F0, p->field124);
    func_0010B244(p->field26C4, p->field128);
    func_00105710(&left, func_0010F894(p->model), D_006C28D0);
    func_00105710(&right, func_0010F894(p->model), D_006C28E8);
    Set(p->left, tmp, left);
    Set(p->right, tmp, right);
    Part *last = p->last;
    (*(const GetWorldMatrix **)p)[11](&tmp, p);
    last->transform = tmp;

    switch (p->bossState) {
    case 0: break;
    case 1:
        switch (p->activeStep()) {
        case 0:
            func_00108990(D_006C2900, 0.0f);
            func_00104470(p, 1);
            p->stepDelay = 0.2f;
            break;
        case 1:
            func_001043E8(p, 2, 1);
            break;
        case 2:
            break;
        }
        break;
    case 2: func_00489A18(p); break;
    case 3: func_00489D44(p); break;
    case 4: func_00489F20(p); break;
    case 5: boss_Laser_006A5530_create(p); break;
    case 6: func_0048A994(p); break;
    case 7: func_0048ABAC(p); break;
    case 8: func_0048AE20(p); break;
    case 9: func_0048AFE0(p); break;
    case 10: func_0048B294(p); break;
    case 11: func_0048B3A4(p); break;
    case 12: func_0048B4B4(p); break;
    case 13: func_0048B720(p); break;
    case 14: func_0048B984(p); break;
    case 15: func_0048BBC0(p); break;
    case 16:
        if (p->activeStep() == 0) {
            D_00631690 = 1;
            func_0048BD84(p);
            func_00104470(p, 1);
        }
        break;
    }

    s32 index = func_0036F508(D_00698E48, 0, 4);
    /* matching device: copy the four entries together to preserve load order. */
    __builtin_memcpy(&choices, &D_006C28C0, sizeof(choices));
    f32 ratio = p->value / p->maximum;
    s32 percent = (s32)(ratio * 100.0f);
    s32 ticks = D_0072C780++;
    if (ticks >= 26 && percent < 20 && percent > 0) {
        Octaword_fromText(&name, choices.items[index]);
        Vec save;
        /* matching device: schedule the position load between the name transfers. */
        asm("lqc2 %0,%1" : "=j"(save) : "m"(p->position));
        origin = save;
        effect = name;
        /* matching device: scale the returned vector in vf2. */
        register Vec v asm("vf2") = (Vec)func_00359D08();
        v = __builtin_mips5900_vmulf(15, v, 20.0f, v);
        Vec pos = __builtin_mips5900_vadd(15, origin, v, origin);
        /* matching device: reuse t6 for both zero components. */
        register f32 zero asm("t6") = 0.0f;
        s128 xy = m2c_ee_ppacw_bits(20.0f, zero);
        s128 zw = m2c_ee_ppacw_bits(zero, 30.0f);
        Vec up = (Vec)m2c_ee_ppacw(zw, xy);
        pos = __builtin_mips5900_vadd(15, pos, up, pos);
        func_00165578(result, &effect, (s128)pos);
        D_0072C780 = 0;
        if (++D_0072C788 == 4) {
            func_0010CD14(p->field21C0);
            D_0072C788 = 0;
        }
    }
    func_002464D0(p->field23B0);
    p->elapsed += p->frameTime;
    if (p->model) {
        D_0072C78C -= p->frameTime;
        s128 wave = m2c_ee_vec4_bits(0.0f, D_0072C78C, 0.0f, 0.0f);
        void *handle = func_0010F894(p->model);
        Octaword_fromText(&name, D_006C2908);
        func_0026B1E0(handle, &name, 0, wave);
        if (D_0072C78C >= 1.0f)
            D_0072C78C -= 1.0f;
        if (D_0072C78C <= -1.0f)
            D_0072C78C += 1.0f;
    }
    if (p->bossState != 1 && p->bossState != 4) {
        func_001089CC(&name);
        Octaword_fromText(&other, D_006C2900);
        if (name == other)
            func_00108A08(0.5f);
    }
}
