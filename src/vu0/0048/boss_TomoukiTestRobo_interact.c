/* matching device: -mvu0-use-vf1-vf31 keeps the direction and offset in VU registers. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* Record layout follows the stores in func_00105998. */
typedef struct { u128 a, b; f32 scale; u8 pad[12]; u128 other; s64 id; } Record;
typedef struct Target Target;
struct Target { struct { u8 pad[0x18]; s32 (*notify)(Target *, void *, s32, Record *); } *vt; };
typedef struct { Target *target; s32 arg; } Hit;
typedef struct { Hit *hits; s32 count; u8 flags; } Query;
Record *func_00105998(Record *, const char *, u128, u128, s64);
s32 isPlayer(s32);
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(s32 *);
extern u64 D_006A2F28;
extern char D_006C1858[];

/* Query and hit layouts are inferred from the eight-byte stride and the callback. */
void boss_TomoukiTestRobo_interact(void *self)
{
    Query query;
    Record record;
    void *obj = self;
    /* matching device: preserve the object pointer before the distance test. */
    asm("" : "+r"(obj));
    if (__builtin_fabsf(M2C_FIELD(self, f32 *, 0x140) + M2C_FIELD(self, f32 *, 0x160)) > 30.0f) {
        f32 radius = 15.0f;
        Vec dir = M2C_FIELD(obj, Vec *, 0x100);
        Vec pos = M2C_FIELD(obj, Vec *, 0xF0);
        dir = __builtin_mips5900_vmulf(15, dir, radius, dir);
        pos = __builtin_mips5900_vadd(15, pos, dir, pos);
        f32 height = 10.0f;
        f32 zero = 0.0f;
        /* matching device: keep the upper pair in t5 across the two scalar packs. */
        register s128 zw asm("t5") = m2c_ee_ppacw_bits(zero, zero);
        /* matching device: the final pack reads only the two defined scalar lanes per pair. */
        s128 xy = m2c_ee_ppacw_bits(height, zero);
        Vec offset = (Vec)m2c_ee_ppacw_bits(zw, xy);
        pos = __builtin_mips5900_vadd(15, pos, offset, pos);
        func_0028552C(&query, (s128)pos, radius, obj, 4);

        s32 i;
        for (i = 0; i < query.count; ++i) {
            Target *target = query.hits[i].target;
            if (isPlayer((s32)target)) {
#ifdef VERSION_SCPS_15096
                s32 param = query.hits[i].arg;
                u64 id = D_006A2F28++;
                func_00105998(&record, D_006C1858, 0, 0, id);
#else
                u64 id = D_006A2F28++;
                func_00105998(&record, D_006C1858, 0, 0, id);
                s32 param = query.hits[i].arg;
                record.a = M2C_FIELD(obj, u128 *, 0x100);
#endif
                target->vt->notify(target, obj, param, &record);
            }
        }
        func_0044BE94((s32 *)&query);
    }
}
