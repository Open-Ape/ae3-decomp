#include "m2c_ee_packed.h"
#include "m2c_macros.h"
#include "name_compare.h"
#include "game/entity/parts.h"

/* matching device: -fforce-addr materializes the key addresses.
 * -fno-strict-aliasing preserves the loads through the inferred member types. */
typedef struct Key { s128 low, high; } Key;
typedef struct { u8 pad[4]; u8 active; } Status;
typedef struct Switch Switch;

struct Switch {
    struct { void (*set)(Switch *, s32); } *vt;
};

extern s128 D_0071B200; /* "Trigger" */
Entity *entities_findByName(const Key *);

/* An empty key leaves the input at its default value. */
/* matching device: reuse one zero key and widen the comparison before the byte test. */
#define READ_FLAG(flag, offset)                                         \
    do {                                                                \
        const Key *key =                                                \
            (const Key *)(M2C_FIELD(self, u8 **, 0x14) + (offset));     \
        s32 eq;                                                         \
        blank.low = 0;                                                  \
        blank.high = 0;                                                 \
        eq = sameName(key->low, blank.low) &&                           \
             sameName(key->high, blank.high);                           \
        if ((eq ^ 1) & 0xFF) {                                          \
            Entity *item = entities_findByName(key);                           \
            (flag) = ((TriggerPart *)item->vtable->query(item, D_0071B200))->on; \
        }                                                               \
    } while (0)

/* Switches the trigger of this object on while at least one of up to eight named triggers is on. */
void State_ortrigger_onUpdate(void *self)
{
    Key blank;
    Switch *out;
    s32 value;
    /* matching device: declaration order and the s5 and s1 bindings keep the
     * eight inputs in their saved registers across the lookups. */
    s32 flag4 = 0;
    s32 flag0 = 0;
    s32 flag2 = 0;
    s32 flag3 = 0;
    register s32 flag1 asm("s5") = 0;
    s32 flag5 = 0;
    register s32 flag7 asm("s1") = 0;
    s32 flag6 = 0;

    READ_FLAG(flag0, 0x1D0);
    READ_FLAG(flag1, 0x1F0);
    READ_FLAG(flag2, 0x210);
    READ_FLAG(flag3, 0x230);
    READ_FLAG(flag4, 0x250);
    READ_FLAG(flag5, 0x270);
    READ_FLAG(flag6, 0x290);
    READ_FLAG(flag7, 0x2B0);

    out = (Switch *)(M2C_FIELD(self, u8 **, 0x14) + 0x5F0);
    value = 0;
    if (flag0 || flag1 || flag2 || flag3 || flag4 || flag5 || flag6 || flag7) {
        value = 1;
    }
    out->vt->set(out, (u8)value);
}
