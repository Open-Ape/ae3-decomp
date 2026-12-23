#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s128 low, high; } Name;

void func_00229788(void *);
void *_Znwj(u32);
void func_0020B56C(void *, const Name *);
void func_0020B8F0(s32);
s32 func_0020BA94(void);
void func_0020BC3C(void *, s32, f32);
void func_00222CF0(void *, const char *, s32);
s32 *func_002716BC(void);
Name Octaword_fromText(const char *);
void func_00371424(s32 *, s32, s32);
s32 func_0038872C(s32, s32);
void func_003887E8(s32 **, s32, s32);

extern s32 D_006499D4;
extern char D_006E51E0[], D_006E51E8[];
extern char D_006E5200[], D_006E5530[], D_006E5548[], D_006E5868[];

/* Position components are float bit patterns for the packed word operations. */
void func_00226DF8(void *self)
{
    const s32 yBits = 0x4171999A, z0 = 0xC23CCCCD;
    const s32 x1 = 0x429C999A, z1 = 0xC2373333;
    Name name, objectName;
    void *field = (u8 *)self + 0x34;
    func_00222CF0(self, D_006E5868, 5);
    void *extra = _Znwj(4);
    func_00229788(extra);
    M2C_FIELD(self, void **, 0x21C) = extra;
    func_0038872C((s32)field, (s32)D_006E5530);
    if (!D_006499D4)
        func_003887E8(field, (s32)D_006E51E8, (s32)D_006E51E0);

    M2C_FIELD(self, s32 *, 4) = 1;
    s32 *manager = func_002716BC();
    name = Octaword_fromText(D_006E5548);
    func_00371424(manager, (s32)&name, 1);

    /* matching device: share the first two components and the zero lane of both positions. */
    register s32 lane asm("t7") = z0;
    register s32 zero asm("t4") = 0;
    register s32 y asm("t5") = yBits;
    s128 zw0 = m2c_ee_ppacw_bits(zero, lane);
    s128 xy0 = m2c_ee_ppacw_bits(y, y);
    lane = x1;
    s128 xy1 = m2c_ee_ppacw_bits(y, lane);
    lane = z1;
    s128 zw1 = m2c_ee_ppacw_bits(zero, lane);
    s128 first = m2c_ee_ppacw(zw0, xy0);
    s128 second = m2c_ee_ppacw(zw1, xy1);
    M2C_FIELD(self, s128 *, 0x1A0) = second;
    M2C_FIELD(self, s128 *, 0x190) = first;

    void *object = _Znwj(0xA0);
    objectName = Octaword_fromText(D_006E5200);
    func_0020B56C(object, &objectName);
    M2C_FIELD(self, void **, 0x180) = object;
    M2C_FIELD(object, s128 *, 0x30) = M2C_FIELD(self, s128 *, 0x190);
    M2C_FIELD(object, s128 *, 0x40) = M2C_FIELD(self, s128 *, 0x1A0);
    func_0020B8F0((s32)object);
    void *current = (void *)func_0020BA94();
    M2C_FIELD(self, s128 *, 0x1B0) = M2C_FIELD(current, s128 *, 0x10);
    M2C_FIELD(self, s128 *, 0x1C0) = M2C_FIELD(current, s128 *, 0x20);
    func_0020BC3C(M2C_FIELD(self, void **, 0x180), 0, 0.8f);
}
