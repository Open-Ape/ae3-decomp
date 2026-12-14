#include "common.h"
#include "placeholder.h"

struct Object { s32 v[7]; };

extern "C" {
extern void *D_006A3320;
extern char D_006F6480[], D_006F6488[], D_006F6498[], D_006F64D0[], D_006F64D8[], D_006F6660[], D_006F6670[], D_006F6680[], D_006F6690[], D_006F6698[], D_006F64A8[], D_006F64B0[], D_006F64B8[], D_006F64C0[], D_006F64C8[], D_006F64E0[], D_006F64F0[], D_006F6500[], D_006F6510[], D_006F6520[], D_006F6530[], D_006F6540[], D_006F6550[], D_006F6560[], D_006F6570[], D_006F6578[], D_006F6580[], D_006F6588[], D_006F6590[], D_006F6598[], D_006F65A8[], D_006F65B8[], D_006F65C8[], D_006F65D8[], D_006F65E8[], D_006F65F8[], D_006F6608[], D_006F6618[], D_006F6628[], D_006F6638[], D_006F6648[], D_006F6658[];
void *_Znwj(unsigned int);
bool func_00288498(s32, s32, s32);
void *func_0038FCC4(void *, char *, char *, char *);
void func_0038D2DC(Object *, void *);
void func_0038D610(Object *, s32);
void func_0038DA5C(Object *, s32);
void func_0038E0F4(Object *, s32);
void func_0038E364(Object *, s32);
void func_0038D280(Object *);
void func_0038E3D0(Object *, s32, s32);
s32 func_0038E4BC(Object *, char *);
int sprintf(char *, const char *, ...);
}

static inline void *resource(void)
{
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    return D_006A3320;
}

static inline Object *create(void)
{
    Object *o = (Object *)_Znwj(sizeof(Object));
    o->v[0] = 0;
    o->v[2] = 0;
    o->v[1] = 0;
    o->v[3] = 0;
    o->v[4] = 0;
    o->v[5] = 0;
    return o;
}

#define OBJ(off) FIELD(self, Object *, off)
struct S6 {
    f32 a0[5];
    u8 pad14[0xE0 - 0x14];
    s32 aE0[10];
    u8 pad108[0x130 - 0x108];
    s32 a130[10];
    u8 pad158[0x180 - 0x158];
    f32 a180[10];
    u8 pad1A8[0x1D0 - 0x1A8];
    f32 a1D0[10];
};
struct S4 {
    u8 pad0[0x20];
    s32 a20[5];
    u8 pad34[0x110 - 0x34];
    s32 a110[10];
    u8 pad138[0x160 - 0x138];
    s32 a160[10];
    u8 pad188[0x200 - 0x188];
    s32 a200[10];
    u8 pad228[0x270 - 0x228];
    f32 a270[5];
};

extern "C" void func_002A982C(u8 *self)
{
    char buf[16];
    Object *o;

    func_00288498(10, 0x40, 0);
    FIELD(self, f32, 4) = 1.0f;
    FIELD(self, s32, 8) = 0;
    FIELD(self, s8, 0) = 0;
    for (s32 i = 0; i < 5; i++) {
        S6 *p6 = (S6 *)(self + 0xC);
        p6->a0[i] = i * 4 + 35;
    }
    FIELD(self, s32, 0x288) = 0;
    o = create();
    OBJ(0x40) = o;
    func_0038D2DC(o, func_0038FCC4(resource(), D_006F6488, D_006F6480, D_006F6498));
    func_0038D610(o, 10);
    func_0038DA5C(OBJ(0x40), 12);
    func_0038E0F4(OBJ(0x40), 5);
    FIELD(self, s32, 0x54) = func_0038E4BC(OBJ(0x40), D_006F64A8);
    FIELD(self, s32, 0x50) = func_0038E4BC(OBJ(0x40), D_006F64B0);
    FIELD(self, s32, 0x4C) = func_0038E4BC(OBJ(0x40), D_006F64B8);
    FIELD(self, s32, 0x48) = func_0038E4BC(OBJ(0x40), D_006F64C0);
    FIELD(self, s32, 0x44) = func_0038E4BC(OBJ(0x40), D_006F64C8);
    o = create();
    OBJ(0x58) = o;
    func_0038D2DC(o, func_0038FCC4(resource(), D_006F64D0, D_006F6480, D_006F6498));
    func_0038D610(o, 10);
    func_0038DA5C(OBJ(0x58), 12);
    func_0038E0F4(OBJ(0x58), 5);
    func_0038E364(OBJ(0x58), 4);
    func_0038D280(OBJ(0x58));
    func_0038E3D0(OBJ(0x58), func_0038E4BC(OBJ(0x58), D_006F64D8), 7);
    FIELD(self, f32, 0x5C) = FIELD(OBJ(0x58)->v[0], f32, 8) - 1.0f;
    FIELD(self, s32, 0x60) = func_0038E4BC(OBJ(0x58), D_006F64E0);
    FIELD(self, s32, 0x64) = func_0038E4BC(OBJ(0x58), D_006F64F0);
    FIELD(self, s32, 0x68) = func_0038E4BC(OBJ(0x58), D_006F6500);
    FIELD(self, s32, 0x6C) = func_0038E4BC(OBJ(0x58), D_006F6510);
    FIELD(self, s32, 0x70) = func_0038E4BC(OBJ(0x58), D_006F6520);
    FIELD(self, s32, 0x74) = func_0038E4BC(OBJ(0x58), D_006F6530);
    FIELD(self, s32, 0x78) = func_0038E4BC(OBJ(0x58), D_006F6540);
    FIELD(self, s32, 0x7C) = func_0038E4BC(OBJ(0x58), D_006F6550);
    FIELD(self, s32, 0x80) = func_0038E4BC(OBJ(0x58), D_006F6560);
    FIELD(self, s32, 0x84) = func_0038E4BC(OBJ(0x58), D_006F6570);
    FIELD(self, s32, 0x88) = func_0038E4BC(OBJ(0x58), D_006F6578);
    FIELD(self, s32, 0x8C) = func_0038E4BC(OBJ(0x58), D_006F6580);
    FIELD(self, s32, 0x90) = func_0038E4BC(OBJ(0x58), D_006F6588);
    FIELD(self, s32, 0x94) = func_0038E4BC(OBJ(0x58), D_006F6590);
    FIELD(self, s32, 0x9C) = func_0038E4BC(OBJ(0x58), D_006F6598);
    FIELD(self, s32, 0xA0) = func_0038E4BC(OBJ(0x58), D_006F65A8);
    FIELD(self, s32, 0xA4) = func_0038E4BC(OBJ(0x58), D_006F65B8);
    FIELD(self, s32, 0xA8) = func_0038E4BC(OBJ(0x58), D_006F65C8);
    FIELD(self, s32, 0xAC) = func_0038E4BC(OBJ(0x58), D_006F65D8);
    FIELD(self, s32, 0xB0) = func_0038E4BC(OBJ(0x58), D_006F65E8);
    FIELD(self, s32, 0xB4) = func_0038E4BC(OBJ(0x58), D_006F65F8);
    FIELD(self, s32, 0xB8) = func_0038E4BC(OBJ(0x58), D_006F6608);
    FIELD(self, s32, 0xBC) = func_0038E4BC(OBJ(0x58), D_006F6618);
    FIELD(self, s32, 0xC0) = func_0038E4BC(OBJ(0x58), D_006F6628);
    FIELD(self, s32, 0xC4) = func_0038E4BC(OBJ(0x58), D_006F6638);
    FIELD(self, s32, 0xC8) = func_0038E4BC(OBJ(0x58), D_006F6648);
    FIELD(self, s32, 0xCC) = func_0038E4BC(OBJ(0x58), D_006F6658);
    FIELD(self, s32, 0xD4) = 0;
    FIELD(self, s32, 0x22C) = 0;
    FIELD(self, s32, 0xDC) = func_0038E4BC(OBJ(0x58), D_006F6660);
    func_0038E3D0(OBJ(0x58), FIELD(self, s32, 0xDC), 1);
    for (s32 i = 0; i < 10; i++) {
        S6 *p6 = (S6 *)(self + 0xC);
        S4 *p4 = (S4 *)(self + 4);
        sprintf(buf, D_006F6670, i + 1);
        p6->aE0[i] = func_0038E4BC(OBJ(0x58), buf);
        sprintf(buf, D_006F6680, i + 1);
        p4->a110[i] = func_0038E4BC(OBJ(0x58), buf);
        sprintf(buf, D_006F6690, i + 1);
        p6->a130[i] = func_0038E4BC(OBJ(0x58), buf);
        sprintf(buf, D_006F6698, i + 1);
        p4->a160[i] = func_0038E4BC(OBJ(0x58), buf);
        p4->a200[i] = 0;
        p6->a180[i] = (10 - i) * 3;
        p6->a1D0[i] = 1.0f;
    }
    for (s32 i = 0; i < 5; i++) {
        S4 *p4 = (S4 *)(self + 4);
        p4->a20[i] = 0;
        p4->a270[i] = (f32)(i + 1) * 12.0f;
        FIELD(i + (s32)self, bool, 0x38) = false;
    }
    FIELD(self, s32, 0x28C) = 0;
}
