#include "common.h"
#include "game/entity/SaruCar2Entity.h"

void EffectPlacement_setMatrix(void *, void *);
s32 EffectHandle_isAlive(void *);
void *EffectHandle_placement(u16 *);
/* The tail call forwards the index and the output matrix to LocatorList_getMatrix. */
s32 LocatorSet_getMatrix(s32 *, s32, void *);
void Matrix_construct(void *);
typedef struct { s128 x, y, z, w; } Matrix;
/* matching device: pass the position in a packed integer register for both transforms. */
Matrix *Matrix_makeTranslation(void *, s128);

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the fourth basis vector in vf0. */
register v4sf basis asm("vf0");

static inline s128 TransformOrigin(const v4sf *m)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, m[0], basis, 1, m[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m[1], basis, 2, m[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m[2], basis, 4, m[2]);
    /* matching device: keep the fourth column in vf1 through the multiply-add. */
    register v4sf w asm("vf1") = m[3];
    __asm__("" : "+j"(w));
    v4sf result = __builtin_mips5900_vmaddbc(15, acc, w, basis, 8, w);
    /* matching device: retain w until the result reaches a separate register. */
    __asm__("" : "+j"(result) : "j"(w));
    return (s128)result;
}

/* Keeps the two tail lamp effects at the back of the car; called before each drawing. */
void SaruCar2Entity_placeTailLamps(SaruCar2Entity *self) {
    u8 sp[0xC0] __attribute__((aligned(16)));
    s128 first;
    s128 second;
    void *secondHandle;
    void *firstHandle;
    Matrix *source1;
    Matrix *source2;

    if (self->fC20 != 0) {
        if (self->fC0C != 0) {
            firstHandle = &self->fC24[0];
            Matrix_construct(sp);
            LocatorSet_getMatrix(self->bones, self->leftMark, sp);
            first = TransformOrigin((const v4sf *)sp);
            LocatorSet_getMatrix(self->bones, self->rightMark, sp);
            second = TransformOrigin((const v4sf *)sp);
            if (EffectHandle_isAlive(firstHandle) != 0) {
                Matrix_construct((sp + 0x80));
                source1 = Matrix_makeTranslation((sp + 0x80), first);
                *(Matrix *)(sp + 0x40) = *source1;
                EffectPlacement_setMatrix(EffectHandle_placement(firstHandle), (sp + 0x40));
            }
            secondHandle = &self->fC24[2];
            if (EffectHandle_isAlive(secondHandle) != 0) {
                Matrix_construct((sp + 0x40));
                source2 = Matrix_makeTranslation((sp + 0x40), second);
                *(Matrix *)(sp + 0x80) = *source2;
                EffectPlacement_setMatrix(EffectHandle_placement(secondHandle), (sp + 0x80));
            }
        }
    }
}
