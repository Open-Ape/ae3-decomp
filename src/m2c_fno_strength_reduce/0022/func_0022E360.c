/* matching device: -fno-strength-reduce keeps the counted loops */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad[0x284];
    Pair p;
    void *owner;
} EntryView;

typedef struct {
    u8 pad0[0x40];
    s32 idx;
    s32 sub[8];
    s32 a[8][8];
    s32 b[8][8];
    s32 state[8];
} Obj;

void *func_0041B800(s32);
void func_0025AD04(void *);
void func_0025B1BC(void *, s32);
void func_0025B9F4(void *, void *, s32);

static inline Obj *create(void *a0, s32 a1, Pair a2, s32 a3) {
    Obj *p = func_0041B800(0x330);
    func_0025AD04(p);
    if (p != 0) {
        Pair tmp = a2;
        s32 i = p->idx;
        EntryView *e = (EntryView *)((u8 *)p + i * 16);
        p->state[i] = 2;
        e->owner = a0;
        p->a[i][p->sub[i]] = 0;
        p->b[i][p->sub[i]] = 0;
        e->p.a = tmp.a;
        e->p.b = tmp.b;
        func_0025B1BC(p, a1);
        func_0025B9F4(a0, p, a3);
    }
    return p;
}

#include "m2c_macros.h"
void func_002573CC();
void func_0025B550();
void func_0028E6A4();
s32 func_0036F508();
extern s32 D_00647CAC;
extern s32 D_006487A8[];
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006AE788;
extern M2C_UNK D_006E7F28;
extern Pair D_006E7F20;

void func_0022E360(void *arg0) {
    s32 *var_t7_2;
    s32 *var_t7_3;
    s32 var_t5;
    s32 var_t6;
    s32 var_t6_2;
    s32 var_t6_4;
    s32 var_t6_5;
    s32 var_t6_6;
    void *var_t6_3;
    void *var_t7;

    func_0025B550(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE788;
    func_0028E6A4(arg0 + 0x238);
    func_002573CC(arg0 + 0x770);
    func_002573CC(arg0 + 0x830);
    M2C_FIELD(arg0, s32 *, 0x8F0) = 0;
    /* matching device: retain both empty member initialization loops. */
    s32 i = 1;
    do { i--; } while (i != -1);
    s32 j = 4;
    do { j--; } while (j != -1);
    var_t6_3 = arg0 + 0xA34;
    var_t5 = 4;
    do {
        var_t5 -= 1;
        M2C_FIELD(var_t6_3, s16 *, 0) = -1;
        M2C_FIELD(var_t6_3, s16 *, 2) = -1;
        var_t6_3 += 4;
    } while (var_t5 != -1);
    func_002573CC(arg0 + 0xA90);
    create(arg0, (s32)&D_006E7F28, D_006E7F20, 16);
    M2C_FIELD(arg0, s32 *, 0x8F4) = 0;
    var_t7 = arg0;
    M2C_FIELD(arg0, s32 *, 0x8F8) = 0;
    var_t6_4 = 1;
    M2C_FIELD(arg0, s32 *, 0x8FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x900) = 0;
    M2C_FIELD(arg0, s32 *, 0x908) = 0;
    do {
        M2C_FIELD(var_t7, s32 *, 0x920) = 0;
        var_t6_4 -= 1;
        M2C_FIELD(var_t7, s32 *, 0x918) = 0;
        var_t7 += 4;
    } while (var_t6_4 >= 0);
    var_t7_2 = arg0 + 0x958;
    var_t6_5 = 4;
    do {
        *var_t7_2 = 0;
        var_t6_5 -= 1;
        var_t7_2++;
    } while (var_t6_5 >= 0);
    var_t7_3 = arg0 + 0x9D4;
    var_t6_6 = 0x17;
    do {
        *var_t7_3 = 0;
        var_t6_6 -= 1;
        var_t7_3++;
    } while (var_t6_6 >= 0);
    s32 result = func_0036F508(&D_00698E48, 0, 2);
    s32 ix = D_00647CAC;
    M2C_FIELD(arg0, s32 *, 0x910) = result;

    M2C_FIELD(arg0, s32 *, 0x914) = D_006487A8[ix];
}
