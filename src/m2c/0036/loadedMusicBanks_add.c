#include "common.h"
#include "m2c_macros.h"

s32 loadedMusicBanks_contains();
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructCopy();
void string_constructWithCString();
extern M2C_UNK *D_00698020;

/* Notes that the samples of a costume music are loaded separately, so that the music loader does not read their .bd
 * file too; a known name is ignored. */
void loadedMusicBanks_add(M2C_UNK *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *temp_a1;
    M2C_UNK *var_s0;
    s32 temp_t6;

    var_s0 = arg0;
    temp_a1 = var_s0;
    if (loadedMusicBanks_contains(arg0) == 0) {
        var_s0 = D_00698020;
        string_constructWithCString(sp, temp_a1, (sp + 0x10));
        temp_t6 = M2C_FIELD(var_s0, s32 *, 4);
        if (temp_t6 != M2C_FIELD(var_s0, s32 *, 8)) {
            if (temp_t6 != 0) {
                string_constructCopy(temp_t6, sp);
            }
            M2C_FIELD(var_s0, s32 *, 4) = (s32) (M2C_FIELD(var_s0, s32 *, 4) + 4);
        } else {
            _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(var_s0, temp_t6, sp);
        }
        var_s0 = (void *)(sp + 0x20);
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s0);
        allocator_destruct_Char(var_s0);
        allocator_destruct_base_Char(sp);
    }
}
