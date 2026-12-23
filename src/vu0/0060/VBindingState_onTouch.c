/* Field names are inferred from access offsets and use. */
/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction order and register allocation. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct {
    u8 pad[0xA0];
    Vec position;
    u8 padB0[0x60];
    Vec base;
} Entry;
typedef struct {
    u8 pad[0x260];
    Entry **begin, **end;
} List;
typedef struct {
    u8 pad[0x14];
    List *list;
    u8 pad18[0x28];
    u32 index;
} VBindingState;

extern void _ZSt20__throw_out_of_rangePKc(const char *);
extern const char D_0071C218[];

void VBindingState_onTouch(VBindingState *self, s32 unused, u32 id)
{
    u32 next = id - 100;
    u32 index = self->index;
    if (next != index) {
        List *list = self->list;
        Entry *e;
        Vec delta;
        if (index >= (u32)(list->end - list->begin))
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        Entry **slot = list->begin + index;
        self->index = next;
        e = *slot;
        /* matching device: pack the four scalar zero lanes in GPRs. */
        delta = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);

        Vec scaled = __builtin_mips5900_vmulf(15, delta, 0.2f, delta);
        e->position = __builtin_mips5900_vadd(15, e->base, scaled, scaled);
    }
}
