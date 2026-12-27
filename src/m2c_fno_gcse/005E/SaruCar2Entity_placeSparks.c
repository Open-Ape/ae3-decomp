/* matching device: -fno-gcse keeps the handle computations on separate paths. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

/* The four consecutive quadword copies suggest a matrix. */
typedef struct { s128 row[4]; } Matrix;
void EffectPlacement_setMatrix(void *, void *);
s32 EffectHandle_isAlive(void *);
void EffectHandle_remove(u16 *);
void *EffectHandle_placement(u16 *);
void Matrix_construct(void *);
Matrix *Matrix_makeTranslation(Matrix *, s128);

/* Keeps the spark effect of a badly damaged car at its place, or ends it once the car has blown up; called before each
 * drawing. */
void SaruCar2Entity_placeSparks(u8 *self)
{
    Matrix matrices[2];
    u16 *handle = (u16 *)(self + 0xBF2);
    /* matching device: keep a distinct handle on the inactive path. */
    __asm__("" : "+r"(handle));
    if (self[0xC0C]) {
        if (self[0xBF0]) {
            /* matching device: keep the bits of 7.0f in s1 across matrix initialization. */
            register s32 seven asm("s1") = 0x40E00000;
            s128 position = M2C_FIELD(self, s128 *, 0x30);
            Matrix_construct(&matrices[1]);
            /* matching device: bind the preceding register choice here. */
            __asm__("" : "+r"(seven));
            u16 *active = (u16 *)(self + 0xBF2);
            matrices[0] = *Matrix_makeTranslation(&matrices[1], position);
            EffectPlacement_setMatrix(EffectHandle_placement(active), matrices);
            /* matching device: pack the scalar bit patterns into four lanes. */
            M2C_FIELD(EffectHandle_placement(active), s128 *, 0x40) =
                m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(0x3F800000, seven),
                                  m2c_ee_ppacw_bits(seven, seven));
        }
    } else if (EffectHandle_isAlive(handle)) {
        EffectHandle_remove(handle);
    }
}
