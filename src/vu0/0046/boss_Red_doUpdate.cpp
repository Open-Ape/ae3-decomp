#include "common.h"

/* matching device: enable VU0 arithmetic with -mvu0-use-vf1-vf31. */
typedef s128 Vec;
typedef float Vf __attribute__((vector_size(16)));
struct Lane { Vec *p; s32 index; u8 pad[8]; };
struct Matrix { Vec rows[4]; };
struct Target;
struct Table { void *pad[6]; void (*set)(Target *, Vec); };
struct Target { Table *table; };

/* The state, positions, timer and subobjects are inferred from their uses. */
struct boss_Red {
    u8 pad[0x58];
    s32 state;
    u8 gap5C[0x84];
    void *model;
    Vec position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[4], field128[4], field12C[0x64];
    s32 first, second;
    u8 gap198[0xD];
    u8 active;
    u8 gap1A6[0xA], field1B0[0x2B0], field460[0x124];
    f32 timer;
    u8 gap588[0x98];
    Vec step;
    u8 gap630[0x54];
    f32 value;
    u8 gap688[4];
    f32 limit;
    u8 gap690[0x154];
    f32 weight;
    u8 gap7E8[0x18], field800[0x20];
    s32 flag;
    u8 gap824[0xB5C], field1380[0x20], field13A0[1];
};

extern "C" {
void func_0010A474(void *, void *);
void func_0010B244(void *, void *);
void func_0010B020(void *);
void func_002464D0(void *);
void *func_0010F894(void *);
void func_0026B3A4(void *, s32);
void func_00105710(Matrix *, void *, const char *);
Vec func_0044BD80(Vec, s32, f32);
void *func_00281870();
void *func_00281994(void *);
Target *func_0027CCFC(void *, s32);
s32 func_00112CC4();
void func_0010ACF0(void *, f32);
void func_0044BDCC(Lane *, Vec *, s32);
f32 func_0044BD5C(Vec, s32);
Vec func_00108830();
void func_00105FD4(Vec);
s32 func_00108894(Vec, f32);
Vec func_001088D4(Vec, f32);
extern const char D_006BEBC8[], D_006BEBD8[];
void func_0046F8CC(boss_Red *);
void func_004703BC(boss_Red *);
void func_004709DC(boss_Red *);
void func_00470B5C(boss_Red *);
void func_00470E10(boss_Red *);
void func_004714BC(boss_Red *);
void func_00471758(boss_Red *);
void func_004719DC(boss_Red *);
void func_004721BC(boss_Red *);
void func_004724E8(boss_Red *);
void func_0047278C(boss_Red *);
void func_004731F8(boss_Red *);
void func_00473538(boss_Red *);
void func_004737D0(boss_Red *);
void func_00473A7C(boss_Red *);
void func_00473C4C(boss_Red *);
void func_00473D98(boss_Red *);
void func_0047401C(boss_Red *);
void func_004741A0(boss_Red *);
}

static inline f32 Read(const Lane &l)
{
    u128 t;
    f32 f;
    /* matching device: select a word with the EE shift sequence. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(l.index * 4), "r"(*l.p));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline void Set(Lane &l, Vec *v, s32 index, f32 f)
{
    l.p = v;
    l.index = index;
    *v = func_0044BD80(*v, index, f);
}

static inline f32 Get(Lane &src)
{
    return func_0044BD5C(*src.p, src.index);
}

static inline void Put(Lane &dst, f32 f)
{
    s32 index = dst.index;
    Vec *v = dst.p;
    /* matching device: finish the clamp before fetching the vector. */
    asm("" : "+f"(f) : : "memory");
    *v = func_0044BD80(*v, index, f);
}

static inline bool Reset(const Lane &l)
{
    /* matching device: keep the flag across the mode query. */
    register bool reset asm("s1") = false;
    if (Read(l) > 0.0f && func_00112CC4() != 2)
        reset = true;
    /* matching device: test the low byte in a temporary. */
    register s32 r asm("t7") = (u8)reset;
    return r;
}

extern "C" void boss_Red_doUpdate(boss_Red *p)
{
    Matrix matrix;
    Lane firstW, secondW;
    Lane minX, readMinX, maxX, readMaxX;
    Lane minZ, readMinZ, maxZ, readMaxZ;
    Lane pointZ, writeZ, height, writeHeight;
    Vec first, second, pos, point;
    func_0010A474(p->field1380, p->field128);
    func_0010B244(p->field13A0, p->field12C);
    switch (p->state) {
    case 0: break;
    case 1: func_0046F8CC(p); break;
    case 2: func_004703BC(p); break;
    case 3: func_004709DC(p); break;
    case 4: func_00470B5C(p); break;
    case 5: func_00470E10(p); break;
    case 6: func_004714BC(p); break;
    case 7: func_00471758(p); break;
    case 8: func_004719DC(p); break;
    case 9: func_004721BC(p); break;
    case 10: func_004724E8(p); break;
    case 11: func_0047278C(p); break;
    case 12: func_004731F8(p); break;
    case 13: func_00473538(p); break;
    case 14: func_004737D0(p); break;
    case 15: func_00473A7C(p); break;
    case 16: func_00473C4C(p); break;
    case 18: func_00473D98(p); break;
    case 19: func_0047401C(p); break;
    case 20: func_004741A0(p); break;
    }
    func_0010B020(p->field460);
    p->timer += p->dt;
    if (!p->model)
        return;
    func_002464D0(p->field800);
    if (!p->flag)
        func_0026B3A4(func_0010F894(p->model), 0);
    if (func_0010F894(p->model)) {
        func_00105710(&matrix, func_0010F894(p->model), D_006BEBC8);
        first = matrix.rows[3];
        func_00105710(&matrix, func_0010F894(p->model), D_006BEBD8);
        second = matrix.rows[3];
        Set(firstW, &first, 3, p->weight);
        Set(secondW, &second, 3, p->weight);
        Target *a = func_0027CCFC(func_00281994(func_00281870()), p->first);
        a->table->set(a, first);
        Target *b = func_0027CCFC(func_00281994(func_00281870()), p->second);
        b->table->set(b, second);
    }
    switch (func_00112CC4()) {
    case 0:
    case 1: {
        if (func_00108894(p->position, 90.0f))
            p->position = func_001088D4(p->position, 90.0f);
        Vec sum = (Vec)__builtin_mips5900_vadd(15, (Vf)p->position, (Vf)p->step, (Vf)p->position);
        if (func_00108894(sum, 90.0f)) {
            /* matching device: keep the point in vf1 for the subtraction. */
            register Vf v asm("vf1") = (Vf)func_00108830();
            /* matching device: put the scalar in the low word for the VU0 broadcast. */
            u128 scale;
            asm("" : "=r"(scale) : "0"(1.0f));
            /* matching device: keep the scaled step in vf2. */
            register Vf delta asm("vf2") = __builtin_mips5900_vmulbc(15, (Vf)p->step, (Vf)scale, 1, (Vf)p->step);
            func_00105FD4((Vec)__builtin_mips5900_vsub(15, v, delta, v));
        } else {
            p->position = sum;
        }
        break;
    }
    case 2:
        if (!p->active)
            return;
        /* matching device: retain the position address through all four clamps. */
        register Vec *pv asm("s0") = &pos;
        pos = p->position;
        minX.p = pv;
        minX.index = 0;
        func_0044BDCC(&readMinX, pv, 0);
        Put(minX, Get(readMinX) >? -5.0f);
        func_0044BDCC(&maxX, pv, 0);
        func_0044BDCC(&readMaxX, pv, 0);
        Put(maxX, Get(readMaxX) <? 5.0f);
        func_0044BDCC(&minZ, pv, 2);
        func_0044BDCC(&readMinZ, pv, 2);
        Put(minZ, Get(readMinZ) >? -110.0f);
        func_0044BDCC(&maxZ, pv, 2);
        func_0044BDCC(&readMaxZ, pv, 2);
        Put(maxZ, Get(readMaxZ) <? 110.0f);
        p->position = pos;
        point = func_00108830();
        pointZ.p = &point;
        pointZ.index = 2;
        if (Read(pointZ) <= -100.0f) {
            Set(writeZ, &point, 2, -100.0f);
            func_00105FD4(point);
        }
        break;
    }
    func_0010ACF0(p->field1B0, p->value / p->limit);
    height.p = &p->position;
    height.index = 1;
    if (Reset(height))
        Set(writeHeight, &p->position, 1, 0.0f);
}
