#include "common.h"
#include "m2c_ee_packed.h"
#include "gcc/stddef.h"

/* Inferred from the lookup calls, the 0x1E0 stride and the final index list. */
struct Name { s128 a, b; };

struct BoneBinding {
    void *model;
    s32 index;
    const s128 *params;
};

struct Entry_0019EB9C {
    u8 pad[0x1D0];
    BoneBinding binding;
    u8 tail[4];
};

enum { BindingCount = 19 };

struct Actor_0019EB9C {
    u8 pad[0x20];
    void *model;
    u8 gap[0xBE0 - 0x24];
    Entry_0019EB9C entries[BindingCount];
    u8 link[0x10];
    s32 indices[BindingCount];
};

/* matching device: keep the field displacement in the loads and stores. */
#define BINDING(row) (*(BoneBinding *)((row) + offsetof(Actor_0019EB9C, entries[0].binding)))

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 Puppet_findNode(void *, const Name *, s32);
void NodeFilter_initialize(void *, void *, s32 *, s32);
extern const char *D_0063F388[];
extern s8 D_00733970;
extern s128 D_00733980[BindingCount];
}

/* During setup, binds each available named node to its breakaway part and builds the node filter for all 19 entries. */
extern "C" void PowerLoader_bindLooseParts(Actor_0019EB9C *self)
{
    if (!D_00733970) {
        /* matching device: use one base for the packed vector stores. */
        s128 *dst = D_00733980;
        dst[0] = m2c_ee_vec4_bits(0.0f, 2.5f, 0.0f, 3.0f);
        dst[1] = m2c_ee_vec4_bits(0.0f, 4.5f, 0.0f, 4.5f);
        dst[2] = m2c_ee_vec4_bits(3.0f, 0.0f, 0.0f, 2.0f);
        dst[3] = m2c_ee_vec4_bits(-3.0f, 0.0f, 0.0f, 2.0f);
        dst[4] = m2c_ee_vec4_bits(0.0f, 1.5f, 0.0f, 3.5f);
        dst[5] = m2c_ee_vec4_bits(0.0f, 0.0f, 1.5f, 2.5f);
        dst[6] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 2.0f);
        dst[7] = m2c_ee_vec4_bits(1.5f, 0.0f, 0.0f, 2.5f);
        dst[8] = m2c_ee_vec4_bits(-1.5f, 0.0f, 0.0f, 2.5f);
        dst[9] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 2.0f);
        dst[10] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 2.0f);
        dst[11] = m2c_ee_vec4_bits(-1.0f, 0.0f, 0.0f, 3.0f);
        dst[12] = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 3.0f);
        dst[13] = m2c_ee_vec4_bits(2.5f, 0.0f, -0.5f, 2.5f);
        dst[14] = m2c_ee_vec4_bits(2.5f, 0.0f, 0.5f, 2.5f);
        dst[15] = m2c_ee_vec4_bits(-2.5f, 0.0f, -0.5f, 2.5f);
        dst[16] = m2c_ee_vec4_bits(-2.5f, 0.0f, 0.5f, 2.5f);
        dst[17] = m2c_ee_vec4_bits(2.0f, 0.0f, 0.0f, 2.5f);
        dst[18] = m2c_ee_vec4_bits(-2.0f, 0.0f, 0.0f, 2.5f);
        /* matching device: schedule the guard store among the vector stores. */
        *(volatile s8 *)&D_00733970 = 1;
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_0019EB9C);
        void *model = self->model;
        /* matching device: the name occupies the second 32-byte stack slot. */
        Name temp[2];
        Octaword_fromText(&temp[1], D_0063F388[i]);
        s32 index = Puppet_findNode(self->model, &temp[1], 0);
        const s128 *params = &D_00733980[i];
        if (index >= 0) {
            BINDING(row).model = model;
            BINDING(row).index = index;
            BINDING(row).params = params;
        }
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_0019EB9C);
        self->indices[i] = BINDING(row).index;
    }
    NodeFilter_initialize(self->link, self->model, self->indices, BindingCount);
}
