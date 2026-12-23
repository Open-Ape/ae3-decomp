#include "common.h"
#include "m2c_macros.h"
typedef int PackedWords __attribute__((vector_size(16)));

static inline _Bool Eq128(u128 a, u128 b)
{
    PackedWords t = __builtin_mips5900_pceqw((PackedWords)a, (PackedWords)b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find_0020B130(const Key *);
void Octaword_fromText(void *, const void *);
void func_00377E50();
void Timer_advance(f32 *, f32);
void func_005DCB84(void *);
extern s128 D_00718730;
extern s128 D_00718740;
extern s32 D_00718750;

void GeneratorEntity_update(void *arg0) {
    s128 sp[2];
    s32 temp_v0_3;
    s32 var_t5;
    void **temp_v0;
    void *temp_v0_2;

    Timer_advance(arg0 + 0x58, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0xE1) != 0) {
        func_005DCB84(arg0);
    } else {
        temp_v0 = (void **)entities_find_0020B130(arg0 + 0xA0);
        if (temp_v0 != NULL) {
            temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_00718730);
            if ((temp_v0_2 != NULL) && (M2C_FIELD(temp_v0_2, u8 *, 4) != 0)) {
                func_005DCB84(arg0);
            }
            Octaword_fromText(sp, &D_00718750);
            var_t5 = 0;
            if (Eq128((s128) M2C_FIELD(arg0, s128 *, 0xC0), sp[0]) != 0) {
                var_t5 = Eq128((s128) M2C_FIELD(arg0, s128 *, 0xD0), sp[1]) != 0;
            }
            if (var_t5 & 0xFF) {
                temp_v0_3 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, D_00718740);
                if (temp_v0_3 != 0) {
                    func_00377E50(temp_v0_3, arg0 + 0x120, 0);
                }
            }
        }
    }
}
