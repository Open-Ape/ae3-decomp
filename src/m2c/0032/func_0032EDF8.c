#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void *func_0031B15C(void *);
extern f32 D_00697008;

/* The time of a motion in frames; the Japanese version has a second factor for it. */
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C;
static inline f32 motionFrames(f32 time) { return time * D_00697008 * D_0069700C; }
#else
static inline f32 motionFrames(f32 time) { return time * D_00697008; }
#endif

void func_0032EDF8(void *arg0, s32 arg1) {
    f32 temp_f20;
    s32 temp_s1;
    s32 temp_t6;
    void *temp_s0;
    void *temp_s2;

    temp_s2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), void **, 4), void **, 0x2E4), void **, 4), void **, 4);
    if ((arg1 & 0xFF) || (motionFrames(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 8), void **, 0x148), f32 *, 0x30)) < 2.0f)) {
        temp_s0 = M2C_FIELD(M2C_FIELD(temp_s2, void **, 8), void **, 0x148);
        temp_f20 = M2C_FIELD(temp_s0, f32 *, 0x34);
        temp_s1 = M2C_FIELD(temp_s0, s32 *, 0x3C);
        func_0031AF8C(func_0031B15C(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), void **, 4), void **, 4), void **, 8)), temp_s0, temp_s1, temp_f20);
        temp_t6 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 8), void **, 0x148), s32 *, 0x40);
        if (temp_t6 > 0) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), void **, 4), void **, 4), void **, 8), void **, 0x140), s32 *, 0x40) = temp_t6;
        }
    }
}
