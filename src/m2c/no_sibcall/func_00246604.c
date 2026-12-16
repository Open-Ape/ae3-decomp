/* matching device: -Os -G0 -fno-optimize-sibling-calls preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
void func_0026B310(void *, s128, f32);

static inline f32 GetW(s128 v) {
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0);
    v4si w = __builtin_mips5900_prot3w((v4si)hi);
    f32 value;
    /* matching device: read the rotated vector's low word. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(w));
    return value;
}

void func_00246604(void *arg0) {
    void *target = M2C_FIELD(arg0, void **, 0x38);
    if (target) {
        s128 *table = M2C_FIELD(arg0, s128 **, 0x20);
        if (table) {
            s32 index = M2C_FIELD(arg0, s32 *, 0x30);
            u128 entry = *(u128 *)((s32)table + (index << 5));
            func_0026B310(target, M2C_FIELD(arg0, s128 *, 0x10), GetW(entry) * M2C_FIELD(arg0, f32 *, 0x28));
        }
    }
}
