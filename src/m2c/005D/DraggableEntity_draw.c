#include "common.h"
#include "m2c_macros.h"

f64 fptodp(f32);
void *func_00378974(void *, void **);
void func_0037A598();
void func_0037FCCC(void *);
extern M2C_UNK D_00717EF8;

void DraggableEntity_draw(u8 *self)
{
    u8 buffer[0x20] __attribute__((aligned(16)));
    u8 *first;
    f64 value;
    u8 *second;
    u8 *third;
    /* matching device: hold the fourth address in s5. */
    register u8 *fourth asm("s5");

    first = self + 0xA0;
    /* matching device: compute the first address before the call. */
    __asm__("" : "+r"(first));
    func_0037FCCC(self + 0x230);
    u8 *member = self + 0xE0;
    second = self + 0xC0;
    third = member;
    fourth = self + 0x100;
    /* matching device: hold the final address across the conversion. */
    __asm__("" : "+r"(fourth));
    value = fptodp(M2C_FIELD(self, f32 *, 0x338));
    u8 *start = self + 0xA0;
    func_00378974(buffer, M2C_FIELD(self, void ***, 0x264));
    func_0037A598(M2C_FIELD(self, s128 *, 0x2E0), &D_00717EF8, buffer,
                  start, second, third, fourth, value);
}
