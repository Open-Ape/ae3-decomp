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

struct Entry_001B4B00 {
    u8 pad[0x1D0];
    BoneBinding binding;
    u8 tail[4];
};

enum { BindingCount = 20 };

struct Actor_001B4B00 {
    u8 pad[0x28];
    void *model;
    u8 gap[0xFF0 - 0x2C];
    Entry_001B4B00 entries[BindingCount];
    u8 link[0x10];
    s32 indices[BindingCount];
};

/* matching device: keep the field displacement in the loads and stores. */
#define BINDING(row) (*(BoneBinding *)((row) + offsetof(Actor_001B4B00, entries[0].binding)))

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 Puppet_findNode(void *, const Name *, s32);
void NodeFilter_initialize(void *, void *, s32 *, s32);
extern const char *D_0063F598[];
extern s8 D_00735850;
extern s128 D_00735860[BindingCount];
}

/* Binds each available joint to its breakaway piece and prepares a filter for the twenty joint indices. */
extern "C" void Elephant_bindLooseParts(Actor_001B4B00 *self)
{
    if (!D_00735850) {
        /* matching device: use one base for the packed vector stores. */
        s128 *dst = D_00735860;
        dst[0] = m2c_ee_vec4_bits(0.0f, -2.0f, 12.0f, 20.0f);
        /* matching device: build row 15 early to retain the shared 7.0f operand. */
        s128 row15 = m2c_ee_vec4_bits(7.0f, 0.0f, 0.0f, 6.5f);
        dst[1] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 9.0f);
        dst[2] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 9.0f);
        dst[3] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 9.0f);
        dst[4] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 9.0f);
        dst[5] = m2c_ee_vec4_bits(0.0f, 4.5f, -1.5f, 4.5f);
        dst[6] = m2c_ee_vec4_bits(0.0f, -9.5f, 0.5f, 7.0f);
        dst[7] = m2c_ee_vec4_bits(0.0f, -9.5f, 0.5f, 7.0f);
        dst[8] = m2c_ee_vec4_bits(0.0f, -8.5f, -1.0f, 6.5f);
        dst[9] = m2c_ee_vec4_bits(0.0f, -8.5f, -1.0f, 6.5f);
        dst[10] = m2c_ee_vec4_bits(0.0f, 2.0f, 7.5f, 11.0f);
        dst[11] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 6.5f);
        dst[12] = m2c_ee_vec4_bits(0.0f, -4.0f, 0.0f, 6.5f);
        dst[13] = m2c_ee_vec4_bits(0.0f, -2.0f, 0.0f, 6.5f);
        dst[14] = m2c_ee_vec4_bits(0.0f, -2.0f, 0.0f, 6.5f);
        dst[15] = row15;
        dst[16] = m2c_ee_vec4_bits(-7.0f, 0.0f, 0.0f, 6.5f);
        dst[17] = m2c_ee_vec4_bits(0.0f, 0.0f, 4.0f, 6.0f);
        dst[18] = m2c_ee_vec4_bits(3.5f, 0.0f, 0.0f, 4.0f);
        dst[19] = m2c_ee_vec4_bits(-3.5f, 0.0f, 0.0f, 4.0f);
        /* matching device: schedule the guard store among the vector stores. */
        *(volatile s8 *)&D_00735850 = 1;
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001B4B00);
        void *model = self->model;
        /* matching device: the name occupies the second 32-byte stack slot. */
        Name temp[2];
        Octaword_fromText(&temp[1], D_0063F598[i]);
        s32 index = Puppet_findNode(self->model, &temp[1], 0);
        const s128 *params = &D_00735860[i];
        if (index >= 0) {
            BINDING(row).model = model;
            BINDING(row).index = index;
            BINDING(row).params = params;
        }
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry_001B4B00);
        self->indices[i] = BINDING(row).index;
    }
    NodeFilter_initialize(self->link, self->model, self->indices, BindingCount);
}
