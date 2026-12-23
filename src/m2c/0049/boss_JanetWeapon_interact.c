#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the eight-byte hit entries and the fields passed through virtual slot 6. */
typedef struct Hit Hit;
typedef struct boss_JanetWeapon boss_JanetWeapon;
typedef struct { s128 dir, pos; f32 amount; u8 pad[12]; s128 zero; s64 tag; } HitData;
struct Hit { s32 (**vt)(Hit *, boss_JanetWeapon *, s32, HitData *); u8 pad[44]; s128 pos; };
typedef struct { Hit *hit; s32 value; } Entry;
typedef struct { Entry *data; s32 count; u8 valid; } List;
struct boss_JanetWeapon {
    u8 pad[0x130];
    s128 pos;
    u8 gap[0x1C];
    void *ref;
    u8 gap2[0x138];
    s64 tag;
    u8 gap3[8];
    f32 radius;
};

void func_0028552C(List *, s128, f32, void *, u8);
void func_0044BE94(List *);

void boss_JanetWeapon_interact(boss_JanetWeapon *self)
{
    List list;
    s128 pos = self->pos;
    /* matching device: load the radius into the outgoing register after the position. */
    register f32 radius asm("$f12") = self->radius;

    func_0028552C(&list, pos, radius, self->ref, 4);
    if (list.valid) {
        s32 i;
        for (i = 0; i < list.count; i++) {
            Entry *base = list.data;
            /* matching device: form the byte offset before adding the list base. */
            Entry *entry = (Entry *)(i * sizeof(Entry) + (u32)base);
            Hit *hit = entry->hit;
            s32 value = entry->value;
            /* matching device: read the hit value before writing the response. */
            asm("" : "+r"(value));
            HitData data;
            data.amount = 20.0f;
            data.pos = hit->pos;
            data.zero = 0;
            data.dir = m2c_ee_vec4_bits(1.0f, 0, 0, 0);
            data.tag = self->tag;
            hit->vt[6](hit, self, value, &data);
        }
    }
    func_0044BE94(&list);
}
