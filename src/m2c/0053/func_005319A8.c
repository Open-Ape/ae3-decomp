#include "mc_access.h"

u32 func_00101460(const void *data, s32 size); /* crc32 */
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);

/* Fills in a saved game; without data it is an empty one. Returns 0 if the data are too long. */
s32 func_005319A8(SaveData *save, const void *data, s32 size)
{
    save->magic = SAVE_MAGIC;
    memset(save->data, 0, sizeof(save->data));
    if (data != NULL) {
        if (size > (s32)sizeof(save->data))
            return 0;
        save->size = size;
        save->used = 1;
        memcpy(save->data, data, size);
    } else {
        save->used = 0;
        save->size = 0;
    }
    save->checksum = func_00101460(&save->magic, sizeof(SaveData) - sizeof(save->checksum));
    return 1;
}
