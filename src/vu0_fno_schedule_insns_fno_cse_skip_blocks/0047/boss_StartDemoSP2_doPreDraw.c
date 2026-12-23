#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* matching device: enable VU0 with -mvu0-use-vf1-vf31. The two matrix paths
   use -fno-schedule-insns and -fno-cse-skip-blocks to retain their load order. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z, w; } Matrix;

Matrix *func_0010647C(Matrix *, s128);
void func_0010E794(void *);
void func_00246604(void *);
s32 func_00267F8C(void *, void *);
void func_00276234(void *, s128 *);
void func_00276538(s32, s128);
void func_002857AC(s32, s128, f32, s128, void *, s32);
void func_00441F40(void *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);
Matrix *func_0047DAE4(Matrix *, s128);

static inline s128 addVector(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}

void boss_StartDemoSP2_doPreDraw(void *self)
{
    struct { Matrix first, translation, second; s128 position; } frame;
    s128 firstOffset;
    s128 offset;
    s128 xAxis, yAxis, zAxis;
    /* matching device: keep the unit W row in t7 and read the VU0 constant. */
    register s128 unitW asm("t7");
    /* matching device: use the architectural zero and one lanes. */
    register Vec unit asm("vf0");
    void *child;

    void *active = M2C_FIELD(self, void **, 0x128);
    if (active != NULL) {
        func_0010E794(active);
    }
    if (M2C_FIELD(self, s32 *, 0x58) == 1) {
        /* matching device: build the two pairs in t7 and t6 before setting the call arguments. */
        register s32 x asm("t7") = 0;
        register s32 y asm("t6") = 0x41F00000;
        s128 hi = m2c_ee_ppacw_bits(x, x);
        s128 lo = m2c_ee_ppacw_bits(y, x);
        /* matching device: complete the low pair before the owner move. */
        asm("" : "+r"(lo));
        /* matching device: retain the final pack for the delay slot. */
        register s32 kind asm("a0") = 4;
        register void *owner asm("a3") = self;
        register s32 n asm("t0") = 0;

        func_002857AC(kind, M2C_FIELD(self, s128 *, 0xF0), 60.0f, m2c_ee_ppacw(hi, lo), owner, n);
    }

    child = M2C_FIELD(self, void **, 0x128);
    firstOffset = addVector(M2C_FIELD(self, s128 *, 0x7B0), M2C_FIELD(self, s128 *, 0x160));
    func_00441F40(&frame.second);
    frame.translation = *func_0047DAE4(&frame.second, firstOffset);
    func_0010647C(&frame.second, M2C_FIELD(self, s128 *, 0x130));
    func_00441F40(&frame.first);
    func_00441F70(&frame.first, &frame.translation, &frame.second);
    M2C_FIELD(child, Matrix *, 0x180) = frame.first;
    frame.position = M2C_FIELD(self, s128 *, 0x7B0);
    func_00276234(M2C_FIELD(self, void **, 0x128), &frame.position);
    func_00276538(M2C_FIELD(self, s32 *, 0x128), M2C_FIELD(self, s128 *, 0x130));
    offset = addVector(M2C_FIELD(self, s128 *, 0x7B0), M2C_FIELD(self, s128 *, 0x160));
    func_00441F40(&frame.first);
    frame.translation = *func_0047DAE4(&frame.first, offset);
    func_0010647C(&frame.first, M2C_FIELD(self, s128 *, 0x130));
    func_00441F40(&frame.second);
    func_00441F70(&frame.second, &frame.translation, &frame.first);
    func_00267F8C(M2C_FIELD(self, void **, 0x124), &frame.second);

    func_00441F40(&frame.translation);
    unitW = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    /* matching device: consume the pinned row before rotating it. */
    __asm__("" : "+r"(unitW));
    yAxis = m2c_ee_pcpyud(unitW, 0);
    frame.second.w = unitW;
    xAxis = m2c_ee_prot3w(yAxis);
    frame.second.y = yAxis;
    zAxis = m2c_ee_prot3w(xAxis);
    frame.translation.y = yAxis;
    frame.second.z = zAxis;
    frame.second.x = xAxis;
    frame.translation.w = unitW;
    frame.translation.x = xAxis;
    frame.translation.z = zAxis;
    func_00267F8C(M2C_FIELD(self, void **, 0x178), &frame.second);
    func_00246604(self + 0x7F0);
}
