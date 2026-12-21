/* func_00277154 returns s32 (as its definition does); with that the call sets v0 and the a0/s1 order after _Znwj follows. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    bool empty() const { return equalHalf(lo, 0) && equalHalf(hi, 0); }
};
struct Params_0030EF74 {
    u8 pad[0x160];
    Name first;
    u8 pad180[0x80];
    Name key;
    u8 pad220[0x198];
    s32 id;
};
struct Model_0030EF74 {
    u8 pad[0x80];
    s128 scale;
    u8 pad90[0x12];
    bool flagA2;
    u8 padA3[9];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
};

extern "C" {
extern u8 D_006354F7;
extern const Name D_00706160, D_00706180, D_007061A0, D_007061C0, D_007061E0, D_00706200, D_00706220;
Model_0030EF74 *_Znwj(u32);
Name *func_0030EC40(Name *, s32);
void func_002758AC(Model_0030EF74 *, void *, s128, s128, Name *, Name *, Name *);
void func_00275460(Model_0030EF74 *, void *, s128, s128, Name *, Name *);
s32 func_00277154(Model_0030EF74 *, Name *, Name *, s32);
void func_00275EA0(Model_0030EF74 *, s32, f32, f32);
f32 func_00271EC4();
f32 func_00271EAC();
void func_00275DD8(Model_0030EF74 *, Name *);
void func_00275E64(Model_0030EF74 *, Name *);
void func_0030ECB0(Model_0030EF74 *, Params_0030EF74 *, u8);
void func_002773BC(Model_0030EF74 *);
s32 func_00207F84();
}

extern "C" Model_0030EF74 *func_0030EF74(void *owner, s128 a, s128 b, Params_0030EF74 *params, u8 flag)
{
    struct { Name first, second, key, name; } work;
    work.first = params->first;
    func_0030EC40(&work.second, params->id);
    if (D_006354F7) {
        work.key.hi = work.key.lo = 0;
        work.second.hi = work.second.lo = 0;
        work.first.hi = work.first.lo = 0;
    }
    Model_0030EF74 *model;
    if (!work.first.empty()) {
        Model_0030EF74 *created = _Znwj(0x180);
        work.key = D_00706160;
        func_002758AC(created, owner, a, b, &params->key, &work.first, &work.key);
        model = created;
    } else if (!work.second.empty()) {
        Model_0030EF74 *created = _Znwj(0x180);
        work.key = D_00706180;
        work.name = D_007061A0;
        func_002758AC(created, owner, a, b, &params->key, &work.name, &work.key);
        model = created;
        work.name = D_007061C0;
        func_00277154(model, &work.name, &work.second, 1);
    } else {
        Model_0030EF74 *created = _Znwj(0x180);
        work.name = D_007061E0;
        func_00275460(created, owner, a, b, &params->key, &work.name);
        model = created;
    }
    if (!work.first.empty() || !work.second.empty()) {
        func_00275EA0(model, 0, 0.0f, 200.0f);
        func_00275EA0(model, 1, 200.0f, func_00271EC4());
    }
    f32 scale = func_00271EAC();
    model->flagBC = true;
    model->scale = m2c_ee_vec4_bits(scale, scale, scale, 0.0f);
    model->flagAC = false;
    work.name = D_00706200;
    func_00275DD8(model, &work.name);
    func_0030ECB0(model, params, flag);
    func_002773BC(model);
    if (func_00207F84()) {
        work.name = D_00706220;
        func_00275E64(model, &work.name);
        model->flagA2 = true;
    }
    return model;
}
