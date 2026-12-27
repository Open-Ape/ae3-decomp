#include "common.h"
#include "m2c_ee_packed.h"

extern "C" void cameraKeeper_clearRecording(void *);

/* Puts the film camera at its starting values and empties its recording; called by the constructor and once more when
 * the film mode starts. */
extern "C" void cameraKeeper_init(u8 *p) {
    *(s32 *)(p + 0x40) = 0;
    *(s128 *)(p + 0x20) = m2c_ee_vec4_bits(0.0f, 0.0f, 35.0f, 0.0f);
    *(s128 *)(p + 0x10) = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
    *(f32 *)(p + 0x30) = 60.0f;
    cameraKeeper_clearRecording(p);
    __asm__ volatile(""); /* matching device: no tail call */
}
