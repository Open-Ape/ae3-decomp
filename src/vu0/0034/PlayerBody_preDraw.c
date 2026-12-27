#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

/* matching device: use VU0 for the vector addition and subtraction. */
typedef float Float4 __attribute__((vector_size(16)));

/* matching device: pack low lanes as two word pairs. */
#define pair(a, b) ({ s128 r; asm("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

void *cameras_getCurrent(void);
void *Model_getShapes(char *);
s32 SensorSet_getCount(void **);
void SensorSet_setTransform(void *, s32, void *);
void SensorSet_getTransform(void *, s32, void *);
void HitList_updateAndDraw(void *);
void *scopeCamera_find(void);
void Costume_preDrawAll(void *);
void PlayerFace_update(void *);
void ModelNode_setMatrix(s32 *, void *);
void ModelHolder_runPreDraw(void *);
void PlayerBody_updateVisibility(void *);
void PlayerBody_readJoints(void *);
void PlayerBody_drawShadows(void *);
s32 PlayerBody_isInAir(void *);
void PlayerEffects_preDraw(void *);
void Mover_makeMatrix(void *, s128);
void Matrix_construct(void *);
extern void *D_00697CF8;

/* The translation occupies the last row of the local matrix. */
void PlayerBody_preDraw(void *self)
{
    Float4 matrix[4];
    void *model;
    /* matching device: reuse s0 for the node and the final loop index. */
    register void *node asm("s0");
    void *group;
    /* matching device: keep the scalar zero and packed zero pair across calls. */
    register s32 scalarZero asm("s2");
    register s128 zeroPair asm("s3");

    PlayerBody_updateVisibility(self);
    if ((M2C_FIELD(self, u8 *, 0x477) != 0) || (node = cameras_getCurrent(), (node == scopeCamera_find()))) {
        /* matching device: keep the bits of 0.1f in t6 for the second lane. */
        register s32 height asm("t6") = 0x3DCCCCCD;
        __asm__("" : "+r"(height));
        scalarZero = 0;
        /* matching device: materialize the scalar zero in s2. */
        __asm__("" : "+r"(scalarZero));
        /* matching device: load the owner in t5 before packing the vector. */
        register void *owner asm("t5") = M2C_FIELD(self, void **, 0x2E4);

        node = M2C_FIELD(owner, s32 **, 4);
        /* matching device: finish the node load before forming the offset. */
        __asm__ volatile("" : : : "memory");
        void *arg = self + 0x10;
        /* matching device: retain the upper pair in t7 until the argument is complete. */
        register s128 zero asm("t7") = pair(scalarZero, scalarZero);
        asm("" : "+r"(zero) : "r"(arg));
        /* matching device: build the argument directly in a1. */
        register s128 low asm("a1");
        asm volatile("ppacw %0,%1,%2" : "=r"(low) : "r"(height), "r"(scalarZero), "r"(arg));
        /* matching device: interleave the zero pair with the first two lanes. */
        asm volatile("ppacw %0,%1,%0" : "+r"(low) : "r"(zero));
        zeroPair = zero;
        Mover_makeMatrix(arg, low);
        ModelNode_setMatrix(node, self + 0x280);
        model = Model_getShapes(*(char **)node);
        node = model;
        if (SensorSet_getCount(model) > 0) {
            Matrix_construct(matrix);
            SensorSet_getTransform(node, 0, matrix);
            if (emptyName(M2C_FIELD(self, s128 *, 0x750))) {
                M2C_FIELD(self, s128 *, 0x750) = (s128)matrix[3];
            }
            s32 active = PlayerBody_isInAir(self);
            /* matching device: initialize t7 after the call on both paths. */
            register s128 offset asm("t7") = 0;
            if (active != 0) {
                offset = pair(zeroPair, pair(0x40C00000, scalarZero));
            }
            Float4 pos = M2C_FIELD(self, Float4 *, 0x750);
            Float4 base = M2C_FIELD(self, Float4 *, 0xD0);
            /* matching device: stage the base vector before subtracting it. */
            __asm__("" : "+j"(base));
            pos = __builtin_mips5900_vadd(15, pos, (Float4)offset, pos);
            matrix[3] = __builtin_mips5900_vsub(15, pos, base, pos);
            SensorSet_setTransform(node, 0, matrix);
        }
        ModelHolder_runPreDraw(M2C_FIELD(self, void **, 0x2E4));
        PlayerBody_readJoints(self);
    }
    PlayerBody_drawShadows(self);
    group = M2C_FIELD(self, void **, 4);
    if (group != 0) {
        Costume_preDrawAll(group);
    }

    /* matching device: start the loop counter in s0 before the cleanup calls. */
    register u32 i asm("s0") = 0;
    HitList_updateAndDraw(D_00697CF8);
    PlayerFace_update(self + 0x2E8);
    PlayerEffects_preDraw(self + 0x3D0);
    do {
        void *slot = self + i * 4;
        ++i;
        void *entry = M2C_FIELD(slot, void **, 0x404);
        if (entry)
            ModelHolder_runPreDraw(entry);
    } while (i < 2);
}
