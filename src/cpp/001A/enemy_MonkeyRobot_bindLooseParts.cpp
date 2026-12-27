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

struct Entry_001A8C9C {
    u8 pad[0x1D0];
    BoneBinding binding;
    u8 tail[4];
};

enum { BindingCount = 19 };

struct Actor_001A8C9C {
    u8 pad[0x38];
    void *model;
    u8 gap[0x1B00 - 0x3C];
    Entry_001A8C9C entries[BindingCount];
    u8 link[0x10];
    s32 indices[BindingCount];
};

/* matching device: keep the field displacement in the loads and stores. */
#define BINDING(row) (*(BoneBinding *)((row) + offsetof(Actor_001A8C9C, entries[0].binding)))

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 Puppet_findNode(void *, const Name *, s32);
void NodeFilter_initialize(void *, void *, s32 *, s32);
extern const char *D_0063F4A8[];
extern s8 D_007347E0;
extern s128 D_007347F0[BindingCount];
}

/* Binds available robot joints to loose part parameters and builds a node filter for all nineteen entries. */
extern "C" void enemy_MonkeyRobot_bindLooseParts(Actor_001A8C9C *self)
{
    if (!D_007347E0) {
        /* matching device: use one base for the packed vector stores. */
        s128 *dst = D_007347F0;
        dst[0] = m2c_ee_vec4_bits(0.0f, 12.0f, 0.0f, 13.0f);
        dst[1] = m2c_ee_vec4_bits(0.0f, -3.0f, 0.0f, 9.0f);
        dst[2] = m2c_ee_vec4_bits(0.0f, 6.0f, 0.0f, 10.0f);
        dst[3] = m2c_ee_vec4_bits(2.5f, 5.5f, 0.0f, 4.0f);
        dst[4] = m2c_ee_vec4_bits(-2.5f, 5.5f, 0.0f, 4.0f);
        dst[5] = m2c_ee_vec4_bits(0.0f, 3.0f, 0.0f, 4.0f);
        dst[6] = m2c_ee_vec4_bits(0.0f, 0.0f, -3.0f, 3.0f);
        dst[7] = m2c_ee_vec4_bits(2.3f, 0.0f, 0.0f, 3.0f);
        dst[8] = m2c_ee_vec4_bits(-2.3f, 0.0f, 0.0f, 3.0f);
        dst[9] = m2c_ee_vec4_bits(4.0f, 0.0f, 0.0f, 4.5f);
        dst[10] = m2c_ee_vec4_bits(-4.0f, 0.0f, 0.0f, 4.5f);
        dst[11] = m2c_ee_vec4_bits(-0.5f, 0.0f, 0.0f, 5.0f);
        dst[12] = m2c_ee_vec4_bits(0.5f, 0.0f, 0.0f, 5.0f);
        dst[13] = m2c_ee_vec4_bits(2.5f, 0.0f, 0.0f, 2.6f);
        dst[14] = m2c_ee_vec4_bits(-2.5f, 0.0f, 0.0f, 2.6f);
        dst[15] = m2c_ee_vec4_bits(4.5f, 0.0f, 0.0f, 5.5f);
        dst[16] = m2c_ee_vec4_bits(-4.5f, 0.0f, 0.0f, 5.5f);
        dst[17] = m2c_ee_vec4_bits(-0.5f, 0.0f, 0.0f, 5.5f);
        dst[18] = m2c_ee_vec4_bits(0.5f, 0.0f, 0.0f, 5.5f);
        /* matching device: schedule the guard store among the vector stores. */
        *(volatile s8 *)&D_007347E0 = 1;
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001A8C9C);
        void *model = self->model;
        /* matching device: the name occupies the second 32-byte stack slot. */
        Name temp[2];
        Octaword_fromText(&temp[1], D_0063F4A8[i]);
        s32 index = Puppet_findNode(self->model, &temp[1], 0);
        const s128 *params = &D_007347F0[i];
        if (index >= 0) {
            BINDING(row).model = model;
            BINDING(row).index = index;
            BINDING(row).params = params;
        }
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001A8C9C);
        self->indices[i] = BINDING(row).index;
    }
    NodeFilter_initialize(self->link, self->model, self->indices, BindingCount);
}
