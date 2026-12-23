#include "common.h"
#include "m2c_macros.h"
M2C_UNK _ZdlPv(void *);
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
void func_001656BC();
void func_00189CAC();
void func_001E9F78();
u8 func_00207F84();
void func_00209140();
void EntityTable_destroy();
void func_0020B86C();
void func_0021ED94();
void func_0021F940();
void func_00234EE0();
void func_0023874C();
void func_00238A78();
void func_00238EFC();
void func_00240674();
void func_0025C26C();
void func_00267658();
void func_0026CB8C();
void func_0026F17C();
M2C_UNK func_00272378();
void * func_00281870();
void func_002819B0();
void func_00284230();
void func_002856E4();
void func_00287460();
void func_00290680();
void func_002915C0();
void func_00291C1C();
void func_00292C24();
void func_0029D440();
void func_002A1694();
void func_002EB054();
void func_0030C868();
void func_00316EB4();
void func_003626D8();
void func_003647B8();
void func_00366020();
void func_00366C4C();
extern M2C_UNK D_00647C98;
extern void *D_0064968C;
extern void *D_00649D60;
extern void *D_00696C80;
extern M2C_UNK D_006E73F0;
extern M2C_UNK D_006E7410;

void func_0022DF48(void) {
    u8 sp[16] __attribute__((aligned(16)));
    typedef struct { s128 a,b; } Name;
    Name name;
    s128 *var_s2;
    void **var_s1;
    void *var_s0;

    var_s2 = &name.a;
#ifndef VERSION_SCPS_15096
    func_0023874C();
#endif
    func_00366C4C(1);
    M2C_FIELD(sp, u8 *, 0) = 0;
    M2C_FIELD(sp, s32 *, 4) = 1;
    M2C_FIELD(sp, u8 *, 8) = 0;
    M2C_FIELD(sp, u8 *, 9) = 0;
    M2C_FIELD(sp, s32 *, 12) = 0;
    func_00284230(sp);
    name = *(const Name *)&D_006E73F0;
    func_001E9F78(var_s2);
    func_00287460();
    func_001656BC();
    func_00234EE0();
    EntityTable_destroy();
    func_00209140();
    func_0020B86C();
    func_002A1694();
    if (func_00207F84() != 0) {
        func_002EB054();
        func_00366020();
    } else {
        func_0026CB8C();
        func_00292C24();
        func_0029D440();
        func_00291C1C();
        func_00240674();
        func_002915C0();
    }
    var_s1 = &D_0064968C;
    func_00189CAC();
    var_s0 = D_0064968C;
    if (var_s0 != NULL) {
        func_0025C26C(var_s0);
        _ZdlPv(var_s0);
    }
    D_0064968C = NULL;
    func_00316EB4();
    var_s1 = &D_00696C80;
    func_003647B8();
    func_003626D8();
    func_00238EFC();
    var_s0 = D_00696C80;
    if (var_s0 != NULL) {
        func_0030C868(var_s0);
        _ZdlPv(var_s0);
    }
    D_00696C80 = NULL;
    func_0021F940();
    var_s1 = &D_00649D60;
    func_0021ED94();
    func_00267658();
    name = *(const Name *)&D_006E7410;
    func_002819B0(func_00281870(), var_s2);
    void *settings = &D_00647C98;
    M2C_FIELD(settings, u8 *, 8) = 0;
    /* matching device: order the byte reset before clearing the settings word. */
    __asm__ volatile("" ::: "memory");
    M2C_FIELD(settings, s32 *, 4) = 0;
    func_00238A78();
    var_s0 = D_00649D60;
    if (var_s0 != NULL) {
        func_00272378(var_s0);
        _ZdlPv(var_s0);
    }
    D_00649D60 = NULL;
    func_002856E4();
    func_00290680();
    func_0026F17C();
    func_00366C4C(0);
}
