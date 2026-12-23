/* matching device: enable VU0 to add the offset to the point. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 first, second; } Name;
extern const Name D_0070C6F0;
extern const char D_0070C710[];
s32 func_00246370(void);
void func_002464B0(void *, s32, f32, f32);
void func_00168AD8(f32, f32);
Name Octaword_fromText(const char *);
s128 func_0047DACC(s128, f32);
void *func_00165518(void *, Name *, s128, s128);
s32 func_00362178(Name *);
void func_0020C0F8(f32, f32, f32, f32);

void func_0032A928(void *self)
{
    /* The name follows a 16-byte output slot in the call frame. */
    struct { s128 out; Name name; } local;
    Name *key = &local.name;

    f32 zero = 0.0f;
    void *owner = M2C_FIELD(self, void **, 0x68);
    void *target = M2C_FIELD(M2C_FIELD(owner, void **, 4), void **, 8);

    func_002464B0(target, func_00246370(), 1.0f, 1.0f);
    func_00168AD8(1.0f, 0.3f);
    *key = Octaword_fromText(D_0070C710);
    Vec point = (Vec)func_0047DACC(M2C_FIELD(self, s128 *, 0x80), M2C_FIELD(self, f32 *, 0xBC));
    Vec up = (Vec)m2c_ee_vec4_bits(zero, 6.0f, zero, zero);
    s128 xy = m2c_ee_ppacw_bits(1.5f, 1.5f);
    s128 zw = m2c_ee_ppacw_bits(zero, 1.5f);
    s128 size = m2c_ee_ppacw(zw, xy);
    point = __builtin_mips5900_vadd(15, point, up, point);
    func_00165518(&local.out, key, (s128)point, size);
    *key = D_0070C6F0;
    func_00362178(key);
    func_0020C0F8(0.4f, 2.0f, 0.8f, zero);
}
