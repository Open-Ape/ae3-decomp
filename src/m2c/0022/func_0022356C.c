#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s128 low, high; } Name;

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
extern char D_006E51C8[], D_006E51E0[], D_006E51E8[], D_006E51F0[];
extern char D_006E5200[], D_006E5440[], D_006E5458[], D_006E56B8[], D_006E57D8[];

/* The two positions share a Y coordinate. The scalar arguments hold float bits. */
/* matching device: inline the common setup so the position components and
 * names stay constant at each call site. */
static inline __attribute__((always_inline)) void setup(
    void *self, const char *label, s32 id, const char *resource, const char *text,
    s32 x0, s32 yBits, s32 z0, s32 x1, s32 z1)
{
    Name name, objectName;
    void *field = (u8 *)self + 0x34;
    func_00222CF0(self, label, id);
    func_0038872C((s32)field, (s32)resource);
    if (!D_006499D4)
        func_003887E8(field, (s32)D_006E51E8, (s32)D_006E51E0);

    M2C_FIELD(self, s32 *, 4) = 1;
    s32 *manager = func_002716BC();
    name = Octaword_fromText(text);
    func_00371424(manager, (s32)&name, 1);

    /* matching device: use t7 for each changing lane and keep the paired
     * components in t3 and t6 until the second vector is packed. */
    register s32 y asm("t5") = yBits;
    register s32 lane asm("t7") = x0;
    register s128 xy0 asm("t3") = m2c_ee_ppacw_bits(y, lane);
    register s32 zero asm("t4") = 0;
    lane = z0;
    register s128 zw0 asm("t6") = m2c_ee_ppacw_bits(zero, lane);
    lane = x1;
    register s128 xy1 asm("t5") = m2c_ee_ppacw_bits(y, lane);
    lane = z1;
    register s128 zw1 asm("t7") = m2c_ee_ppacw_bits(zero, lane);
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

void func_0022356C(void *self)
{
    setup(self, D_006E56B8, 8, D_006E51C8, D_006E51F0,
          0x425ACCCD, 0x41E66666, 0x42AB0000, 0x40C9999A, 0x42B83333);
}

void func_00225A0C(void *self)
{
    setup(self, D_006E57D8, 3, D_006E5440, D_006E5458,
          0x4199999A, 0x41D5999A, 0x423A0000, 0x42A9CCCD, 0x425B999A);
}
