#include "common.h"
#include "m2c_macros.h"

typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find_0020B130(const Key *);
s32 func_00267F8C();
void *Octaword_fromText(void *, const void *);
void func_00441F40();
extern M2C_UNK D_0071D220;
extern s128 D_0071D9F0;

void TravelDemoManagerEntity_006B7120_interact(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x60] __attribute__((aligned(16)));
    s128 *var_s0;
    void **temp_v0;
    void **var_s1;
    void *var_s2;

    var_s2 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0xB0) == 1) {
        if (M2C_FIELD(arg0, s32 *, 0x68) != 0) {
            Octaword_fromText(sp, &D_0071D220);
            temp_v0 = (void **)entities_find_0020B130((const Key *)sp);
            var_s1 = temp_v0;
            if (temp_v0 != NULL) {
                var_s0 = (void *)(sp + 0x20);
                func_00441F40(var_s0);
                if (M2C_FIELD(*var_s1, s32 (**)(void **, s128, s128 *), 0xC)(var_s1, D_0071D9F0, var_s0) & 0xFF) {
                    func_00267F8C(M2C_FIELD(var_s2, s32 *, 0x68), var_s0);
                }
            }
        }
    }
}
