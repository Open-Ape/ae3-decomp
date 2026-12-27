#include "common.h"
#include "m2c_macros.h"

void CTask_kill(s32);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);

/* Frees the layout and the text of the memory card check when it ends. */
void mgsMemoryCheck_delete(void *arg0) {
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x80);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x80);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0xB8)) & 0xFF) {
        CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, 0xB8)));
    }
    operator_delete(arg0);
}
