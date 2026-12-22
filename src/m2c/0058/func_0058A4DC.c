#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void func_0031AE0C(f32 *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
void func_003497A8(void *, s32);
s32 func_00350F54(s32, s32, void *);
void func_00356708(void *, f32, f32);
extern f32 D_00635484;
extern s32 D_0070AF70;

void func_0058A4DC(void *self)
{
    /* Two 0x30-byte records surround the three position components. */
    u8 buffer[0x70] __attribute__((aligned(16)));
    s32 *reference = &D_0070AF70;
    f32 *position = (f32 *)(buffer + 0x30);
    void *second = buffer + 0x40;
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    void *result;
    /* matching device: reuse the enable value across both calls. */
    s32 one = 1;
    s32 *flag;
    void *member;

    M2C_FIELD(body, s32 *, 0x8B8) = 0;
    func_0031AE0C(position, 1.0f, 1.0f, 11.0f);
    /* matching device: set up a2 before a1 for the first record. */
    register void *out asm("a0") = buffer;
    register void *pos asm("a2") = position;
    register void *ref asm("a1") = reference;
    __asm__("" : "+r"(out));
    func_00350F54((s32)out, (s32)ref, pos);
    func_0031ADC4(position, 1.0f, 10.0f);
    /* matching device: finish the position update before building the second record. */
    __asm__ volatile("" ::: "memory");
    func_00350F54((s32)second, (s32)&D_0070AF70, position);

    result = func_0031AF8C(func_00344DA0(body), buffer, 3, 0.25f);
    M2C_FIELD(M2C_FIELD(result, void **, 0x140), s32 *, 0x40) = one;
    result = func_0031AF8C(result, second, 0, 1.5f);
    flag = &M2C_FIELD(M2C_FIELD(result, void **, 0x140), s32 *, 0x40);
    member = body + 0x3D0;
    body += 0x10;
    *flag = one;
#ifdef VERSION_SCPS_15096
    func_003497A8(member, 0x2A);
#else
    func_003497A8(member, 0x2B);
#endif
    func_00356708(body, 1.2217302f, 0.0f);
    M2C_FIELD(self, s32 *, 0x1AC) = (s32)((D_00635484 * 26.499998f) * 0.016666666f);
    M2C_FIELD(self, f32 *, 0xB4) = 0.93f;
    M2C_FIELD(self, f32 *, 0xB8) = 0.93f;
}
