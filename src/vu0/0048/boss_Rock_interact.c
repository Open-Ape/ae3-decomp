/* matching device: -mvu0-use-vf1-vf31 enables the VU0 normalization sequence. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the eight-byte entries and the stores before the method call. */
typedef struct { void *actor; s32 value; } Entry;
typedef struct { Entry *entries; s32 count; } List;
typedef struct {
    s128 direction, zero;
    f32 strength;
    s128 key;
    u64 serial;
} Message;
typedef struct { List list; Message message; } Work;
typedef s32 (*Send)(void *, void *, s32, Message *);

void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(s32 *);
extern u64 D_006A2F28;

static inline Vec normalize(Vec delta)
{
    /* matching device: use the architectural constant 1.0 in vf0.w. */
    register Vec unit asm("vf0");
    Vec sum = __builtin_mips5900_vmul(15, delta, delta, delta);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    return __builtin_mips5900_vmulf(15, delta,
        __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1)), delta);
}

void boss_Rock_interact(void *self)
{
    Work work;
    s32 i;

    if (M2C_FIELD(self, s32 *, 0x58) == 0) {
        func_0028552C(&work.list, M2C_FIELD(self, s128 *, 0xF0), 10.0f, self, 4);
        i = 0;
        if (work.list.count > 0) {
            do {
                Entry *entry = (Entry *)(i * 8 + (u32)work.list.entries);
                void *actor = entry->actor;
                Vec target = M2C_FIELD(actor, Vec *, 0x30);
                Vec source = M2C_FIELD(self, Vec *, 0x30);
                Vec direction = normalize(__builtin_mips5900_vsub(15, target, source, target));
                work.message.zero = 0;
                work.message.key = 0;
                s32 value = entry->value;
                Send *vt = *(Send **)actor;
                ++i;
                work.message.direction = (s128)direction;
                u64 serial = D_006A2F28++;
                work.message.serial = serial;
                work.message.strength = 20.0f;
                vt[6](actor, self, value, &work.message);
            } while (i < work.list.count);
        }
        func_0044BE94((s32 *)&work.list);
    }
}
