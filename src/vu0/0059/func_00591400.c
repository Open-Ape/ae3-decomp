#include "m2c_ee_packed.h"
#include "m2c_macros.h"

s32 func_0026B4A0(void *);
void func_00441F40(void *);
void *func_003327B0(void *, s32);
void func_0033A08C(void *);
void func_0033A270(void *, void *, void *, s32);
void func_0033BE88(void *, void *, void *, s32);

/* The singleton and field offsets are inferred from its initialization and reset. */
extern struct Controller *D_00697158;
extern const char D_006B2380[];
extern const char D_0070C578[], D_0070C580[];

typedef float Vec __attribute__((vector_size(16)));
/* matching device: enable VU registers and read the unit vector from vf0. */
register Vec unit asm("vf0");

void func_00591400(struct Controller *self, s32 id)
{
    u8 workspace[0xE0] __attribute__((aligned(16)));
    void *first, *second;

    first = (u8 *)self + 0x80;
    func_003327B0(workspace, (s32)D_0070C578);
    second = (u8 *)self + 0xB4;
    func_0033BE88(self, workspace, workspace, 0);
    M2C_FIELD(self, s32 *, 0x6C) = id;
    M2C_FIELD(self, s32 *, 0x70) = 0xD;
    M2C_FIELD(self, s8 *, 0x74) = 0;
    M2C_FIELD(self, s8 *, 0x75) = 0;
    M2C_FIELD(self, s8 *, 0x76) = 0;
    M2C_FIELD(self, const char **, 0) = D_006B2380;
    M2C_FIELD(self, s32 *, 0x78) = 0;
    M2C_FIELD(self, s32 *, 0x7C) = 0;
    func_0033A08C(first);
    func_0033A08C(second);
    func_00441F40((u8 *)self + 0xF0);

    D_00697158 = self;
    void *key = *M2C_FIELD(self, void ***, 4);
    M2C_FIELD(self, s8 *, 0x130) = 0;
    M2C_FIELD(self, s8 *, 0x131) = 0;
    M2C_FIELD(self, s8 *, 0x132) = 0;
    M2C_FIELD(self, s8 *, 0x133) = 0;
    /* matching device: a pointer-width clear keeps this word after the four flag bytes. */
    M2C_FIELD(self, void **, 0x134) = 0;
    func_0026B4A0(key);

    func_003327B0(workspace + 0x20, (s32)D_0070C578);
    func_0033A270(first, workspace + 0x20, workspace + 0x20, 1);
    func_0026B4A0(M2C_FIELD(self, void **, 0x80));
    func_003327B0(workspace + 0x40, (s32)D_0070C580);
    func_0033A270(second, workspace + 0x40, workspace + 0x40, 1);
    func_0026B4A0(M2C_FIELD(self, void **, 0xB4));

    func_00441F40(workspace + 0xA0);
    /* matching device: rotate and copy the unit lanes to form the identity matrix. */
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    M2C_FIELD(self, s128 *, 0x120) = w;
    M2C_FIELD(self, s128 *, 0x100) = y;
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    M2C_FIELD(self, s128 *, 0xF0) = x;
    M2C_FIELD(self, s128 *, 0x110) = z;
}
