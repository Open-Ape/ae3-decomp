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
extern char D_006E51E0[], D_006E51E8[];
extern char D_006E5200[], D_006E53B0[], D_006E53C0[], D_006E5780[];

/* Position components are float bit patterns for the packed word operations. */
void func_00224C48(void *self)
{
    const s32 x0 = 0x413B3333, yBits = 0x41B26666, z0 = 0xC181999A;
    const s32 x1 = 0xC0A9999A, z1 = 0xC29C999A;
    Name name, objectName;
    void *field = (u8 *)self + 0x34;
    func_00222CF0(self, D_006E5780, 3);
    func_0038872C((s32)field, (s32)D_006E53B0);
    if (!D_006499D4)
        func_003887E8(field, (s32)D_006E51E8, (s32)D_006E51E0);

    M2C_FIELD(self, s32 *, 4) = 1;
    s32 *manager = func_002716BC();
    name = Octaword_fromText(D_006E53C0);
    func_00371424(manager, (s32)&name, 1);

    /* matching device: share the Y component between the two positions. */
    register s32 y asm("t5") = yBits;
    /* matching device: reuse t7 for the changing X and Z components. */
    register s32 lane asm("t7") = x0;
    /* matching device: retain the first XY pair in t3. */
    register s128 xy0 asm("t3") = m2c_ee_ppacw_bits(y, lane);
    /* matching device: keep the zero fourth component in t4. */
    register s32 zero asm("t4") = 0;
    lane = z0;
    /* matching device: retain the first ZW pair in t6. */
    register s128 zw0 asm("t6") = m2c_ee_ppacw_bits(zero, lane);
    lane = x1;
    /* matching device: reuse the Y register for the second XY pair. */
    register s128 xy1 asm("t5") = m2c_ee_ppacw_bits(y, lane);
    lane = z1;
    /* matching device: reuse the Z register for the second ZW pair. */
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
