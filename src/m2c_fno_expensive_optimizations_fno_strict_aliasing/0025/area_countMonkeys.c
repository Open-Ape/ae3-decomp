/* matching device: -Os -G0 -fno-expensive-optimizations -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
s32 atexit(void (*)(void));
s32 monkeyMap_isAfterFirstRound();
void * findArea();
void NameMap_construct();
s32 NameMap_find();
s32 MonkeyMapEntry_isPresent();
extern s8 D_0072D450;
extern M2C_UNK D_0072D458;
void monkeyMap_destroyMap(void);

/* How many monkeys there are in one area in the present state of the game, caught or not. */
s32 area_countMonkeys(void *arg0)
{
    s32 temp_a1;
    s32 var_s1;
    s32 var_s3;
    s32 var_t7;
    s32 var_v0;
    void *temp_s0;
    void *temp_t5;
    void *temp_v0;

    temp_s0 = findArea(arg0);
    if (D_0072D450 == 0) {
        NameMap_construct(&D_0072D458);
        D_0072D450 = 1;
        atexit(&monkeyMap_destroyMap);
    }
    temp_v0 = (void *)NameMap_find(&D_0072D458, M2C_FIELD(temp_s0, s32 *, 0x68));
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    var_v0 = 0;
    if (temp_v0 != NULL) {
        temp_a1 = monkeyMap_isAfterFirstRound();
        /* matching device: keep the operand in a register here. */
        __asm__("" : "+f"(var_v0));
        /* matching device: preserve the filter across the list length check. */
        __asm__ volatile("" : "+r"(temp_a1) : : "memory");
        var_v0 = 0;
        if (M2C_FIELD(temp_v0, s32 *, 4) > 0) {
            var_s1 = 0;
            var_s3 = 0;
            /* matching device: constrain the lifetime of var_s3. */
            while (0) {}
            do {
                temp_t5 = M2C_FIELD(temp_v0, void **, 0) + (var_s1 * 0x30);
                var_s1 += 1;
                var_t7 = 0;
                if (sameName(M2C_FIELD(temp_t5, s128 *, 0), M2C_FIELD(arg0, s128 *, 0))) {
                    var_t7 = (sameName(M2C_FIELD(temp_t5, s128 *, 0x10), M2C_FIELD(arg0, s128 *, 0x10)) != 0) & 0xFF;
                }
                if ((u8)var_t7 != 0) {
                    if ((MonkeyMapEntry_isPresent(temp_t5, temp_a1, 0) != 0)) {
                        var_s3 = (var_s3 + 1);
                    }
                }
            } while (var_s1 < M2C_FIELD(temp_v0, s32 *, 4));
            var_v0 = var_s3;
        }
    }
    return var_v0;
}
