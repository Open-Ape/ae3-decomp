/* matching device: limit the scheduler to nine pending memory operations. */
#include "common.h"
#include "m2c_macros.h"
void RangeCameraEntityPart_construct(void *);

/* Start values for the settings of a camera that belongs to a box: empty names, four empty parts, blends of 0.9 seconds. */
void RangeCameraEntitySettings_construct(void *arg0) {
    char * var_s1;
    s32 var_s2;

    var_s1 = arg0 + 0xD0;
    typedef struct { s128 a, b; } Pair;
    Pair tmp;
    tmp.a = 0;
    tmp.b = 0;
    *(Pair *)arg0 = tmp;
    var_s2 = 3;
    do {
        var_s2 -= 1;
        RangeCameraEntityPart_construct(var_s1);
        var_s1 += 0x2E0;
    } while (var_s2 != -1);
    M2C_FIELD(arg0, s128 *, 0xEB0) = 0;
    M2C_FIELD(arg0, s128 *, 0xEC0) = 0;
    M2C_FIELD(arg0, s128 *, 0xE90) = 0;
    M2C_FIELD(arg0, s128 *, 0xEA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xE70) = 0;
    M2C_FIELD(arg0, s128 *, 0xE80) = 0;
    M2C_FIELD(arg0, s128 *, 0xE50) = 0;
    M2C_FIELD(arg0, s128 *, 0xE60) = 0;
    M2C_FIELD(arg0, s128 *, 0xE30) = 0;
    M2C_FIELD(arg0, s128 *, 0xE40) = 0;
    M2C_FIELD(arg0, s128 *, 0xE10) = 0;
    M2C_FIELD(arg0, s128 *, 0xE20) = 0;
    M2C_FIELD(arg0, s128 *, 0xDF0) = 0;
    M2C_FIELD(arg0, s128 *, 0xE00) = 0;
    M2C_FIELD(arg0, s128 *, 0xDD0) = 0;
    M2C_FIELD(arg0, s128 *, 0xDE0) = 0;
    M2C_FIELD(arg0, s128 *, 0xDB0) = 0;
    M2C_FIELD(arg0, s128 *, 0xDC0) = 0;
    M2C_FIELD(arg0, s128 *, 0xD90) = 0;
    M2C_FIELD(arg0, s128 *, 0xDA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xD70) = 0;
    M2C_FIELD(arg0, s128 *, 0xD80) = 0;
    M2C_FIELD(arg0, s128 *, 0xD50) = 0;
    M2C_FIELD(arg0, s128 *, 0xD60) = 0;
    M2C_FIELD(arg0, s128 *, 0xD30) = 0;
    M2C_FIELD(arg0, s128 *, 0xD40) = 0;
    M2C_FIELD(arg0, s128 *, 0xD10) = 0;
    M2C_FIELD(arg0, s128 *, 0xD20) = 0;
    M2C_FIELD(arg0, s128 *, 0xCF0) = 0;
    M2C_FIELD(arg0, s128 *, 0xD00) = 0;
    M2C_FIELD(arg0, s128 *, 0xCD0) = 0;
    M2C_FIELD(arg0, s128 *, 0xCE0) = 0;
    M2C_FIELD(arg0, s128 *, 0xCB0) = 0;
    M2C_FIELD(arg0, s128 *, 0xCC0) = 0;
    M2C_FIELD(arg0, f32 *, 0xED8) = 0.9f;
    M2C_FIELD(arg0, f32 *, 0xED4) = 0.9f;
    M2C_FIELD(arg0, _Bool *, 0xED0) = 0;
    M2C_FIELD(arg0, _Bool *, 0xC0) = 0;
    M2C_FIELD(arg0, f32 *, 0xC4) = 0.1f;
    M2C_FIELD(arg0, s128 *, 0xC90) = 0;
    /* matching device: break the long sequence of paired clears at this store. */
    __asm__ volatile("");

    M2C_FIELD(arg0, s128 *, 0xC70) = 0;
    M2C_FIELD(arg0, s128 *, 0xC80) = 0;
    M2C_FIELD(arg0, s128 *, 0xC50) = 0;
    M2C_FIELD(arg0, s128 *, 0xC60) = 0;
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    M2C_FIELD(arg0, s128 *, 0xCA0) = 0;
}
