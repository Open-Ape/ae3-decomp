#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
s32 TexDb_add();
s32 tim2_getSize();
void *MemoryManager_allocate();
M2C_UNK snprintf();
void tim2_writeHeader();
extern M2C_UNK D_00709220;
extern M2C_UNK D_00709230;

#ifdef VERSION_SCPS_15096
/* The Japanese version has one initialize function with the whole code in it, and gives the picture its full height. */
void Tim2_initialize2(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    s8 name[0x20];

    if (*arg0 == NULL) {
        *arg0 = MemoryManager_allocate(tim2_getSize(arg1, arg2), "tim2 buffer", "void Tim2::initialize(int, int, const char*)");
        tim2_writeHeader(*arg0, arg1, arg2);
        if (arg3 == NULL) {
            snprintf(name, sizeof(name), "tim2_%08x", *arg0);
            arg3 = name;
        }
        arg0[1] = TexDb_add(getTexDb(), arg3, *arg0, 0);
    }
}
#else
/* Allocates the monkey book's cursor texture and records two fewer rows in its header, except in the Japanese version,
 * which uses the full height. */
void Tim2_initialize2(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    void *temp_v0;

    if (*arg0 == NULL) {
        temp_v0 = MemoryManager_allocate(tim2_getSize(arg1, arg2), &D_00709220, &D_00709230);
        *arg0 = temp_v0;
        tim2_writeHeader(temp_v0, arg1, arg2 - 2);
        Tim2_addToTexDb(arg0, arg3);
    }
}
#endif
