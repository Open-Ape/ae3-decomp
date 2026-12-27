#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(M2C_UNK *);
extern M2C_UNK *D_00649390;
extern s32 D_00649394;

/* Frees the memory for queued debug shapes when the program ends. */
void DbgDraw_terminate(void) {
    MemoryManager_free(D_00649390);
    D_00649390 = NULL;
    D_00649394 = 0;
}
