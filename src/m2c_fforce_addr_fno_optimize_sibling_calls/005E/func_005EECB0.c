#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find_0020B150(const Key *);
void func_0037F93C(void *, f32);
f32 func_0037F96C(void *);
void func_0037FAF0(void *, f32);
extern s128 D_0071A280;

/* matching device: extract the low word of the packed vector in a GPR. */
static inline f32 GetX(s128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(v));
    return f;
}

/* matching device: force address calculation and retain the final call frame. */
void func_005EECB0(void *arg0) {
    s32 var_t7;
    void **temp_v0;
    void *temp_t6;
    u8 *temp_v0_2;

    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    var_t7 = 0 & 0xFF;
    if (EQ128_ZERO((s128) M2C_FIELD(temp_t6, s128 *, 0x10)) != 0) {
        var_t7 = (EQ128_ZERO((s128) M2C_FIELD(temp_t6, s128 *, 0x20)) != 0) & 0xFF;
    }
    if ((u8)var_t7 == 0) {
        temp_v0 = (void **)entities_find_0020B150(temp_t6 + 0x10);
        if (temp_v0 != NULL) {
            temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_0071A280);
            if (temp_v0_2 != NULL) {
                func_0037F93C(M2C_FIELD(arg0, void **, 0x14), GetX(M2C_FIELD(temp_v0_2, s128 *, 0x80)));
                func_0037FAF0(M2C_FIELD(arg0, void **, 0x14), func_0037F96C(M2C_FIELD(arg0, void **, 0x14)));
            }
        }
    }
}
