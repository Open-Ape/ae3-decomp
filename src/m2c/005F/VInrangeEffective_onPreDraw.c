#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"
#include "game/objects/VInrangeEffective.h"

void *cameras_find();
int playerCamera_find();
s128 simd_withW(s128, f32);
void RangeCameraEntity_computeView();

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }

/* Places the camera of the range in every frame and lets the player camera follow it, probably for a smooth change back. */
void VInrangeEffective_onPreDraw(VInrangeEffective *self) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s128 temp_t6;
    void *temp_a0;
    void *temp_s1;
    /* matching device: keep temp_t5 in t5 across its uses. */
    register void *temp_t5 asm("t5");
    void *temp_v0;
    void *temp_v0_2;

    RangeCameraEntity_computeView(self->owner, (sp + 0x0), (sp + 0x10));
    temp_v0 = cameras_find(self->owner + 0x80);
    temp_s1 = self->owner;
    M2C_FIELD(temp_v0, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(temp_v0, s128 *, 0x40) = M2C_FIELD(sp, s128 *, 0x10);
    temp_v0_2 = (void *)playerCamera_find();
    if (temp_v0_2 != NULL) {
        temp_t5 = M2C_FIELD(temp_s1, void **, 0x1000);

        temp_t6 = M2C_FIELD(temp_t5, s128 *, 0x30);
        M2C_FIELD(temp_v0_2, s128 *, 0x30) = EE_pcpyld(EE_prot3w(EE_ppacw((1.0f), temp_t6)), temp_t6);
        M2C_FIELD(temp_v0_2, s128 *, 0x40) = simd_withW(M2C_FIELD(temp_t5, s128 *, 0x40), (1.0f));
        M2C_FIELD(temp_v0_2, s128 *, 0x70) = simd_withW(M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x1000), s128 *, 0x70), 0.0f);
        M2C_FIELD(temp_v0_2, s128 *, 0x60) = simd_withW(M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x1000), s128 *, 0x60), 0.0f);
    }
    temp_a0 = self->owner;
    (*M2C_FIELD(temp_a0, void (***)(void *, M2C_UNK), 0xF74))(temp_a0 + 0xF74, 1);
}
