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

struct Entry_001AF7B8 {
    u8 pad[0x1D0];
    BoneBinding binding;
    u8 tail[4];
};

enum { BindingCount = 7 };

struct Actor_001AF7B8 {
    u8 pad[0x24];
    void *model;
    u8 gap[0xBF0 - 0x28];
    Entry_001AF7B8 entries[BindingCount];
    u8 link[0x10];
    s32 indices[BindingCount];
};

/* matching device: keep the field displacement in the loads and stores. */
#define BINDING(row) (*(BoneBinding *)((row) + offsetof(Actor_001AF7B8, entries[0].binding)))

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 Puppet_findNode(void *, const Name *, s32);
void NodeFilter_initialize(void *, void *, s32 *, s32);
extern const char *D_0063F550[];
extern s8 D_00734FD0;
extern s128 D_00734FE0[BindingCount];
}

/* Binds available UFO joints to loose part parameters and builds a node filter for all seven entries. */
extern "C" void enemy_MonkeyUfo_bindLooseParts(Actor_001AF7B8 *self)
{
    if (!D_00734FD0) {
        /* matching device: use one base for the packed vector stores. */
        s128 *dst = D_00734FE0;
        dst[0] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 9.0f);
        dst[1] = m2c_ee_vec4_bits(0.0f, -2.0f, 0.0f, 2.0f);
        dst[2] = m2c_ee_vec4_bits(0.0f, 3.0f, -7.0f, 6.5f);
        dst[3] = m2c_ee_vec4_bits(0.0f, -2.0f, 0.0f, 4.0f);
        dst[4] = m2c_ee_vec4_bits(0.0f, 0.0f, -2.0f, 3.5f);
        dst[5] = m2c_ee_vec4_bits(0.0f, -1.5f, 7.5f, 6.0f);
        dst[6] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 6.0f);
        /* matching device: schedule the guard store among the vector stores. */
        *(volatile s8 *)&D_00734FD0 = 1;
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001AF7B8);
        void *model = self->model;
        /* matching device: the name occupies the second 32-byte stack slot. */
        Name temp[2];
        Octaword_fromText(&temp[1], D_0063F550[i]);
        s32 index = Puppet_findNode(self->model, &temp[1], 0);
        const s128 *params = &D_00734FE0[i];
        if (index >= 0) {
            BINDING(row).model = model;
            BINDING(row).index = index;
            BINDING(row).params = params;
        }
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001AF7B8);
        self->indices[i] = BINDING(row).index;
    }
    NodeFilter_initialize(self->link, self->model, self->indices, BindingCount);
}
