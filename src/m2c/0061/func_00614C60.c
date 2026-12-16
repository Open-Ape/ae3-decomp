#include "common.h"
#include "m2c_macros.h"

typedef struct {
    void **target;
    s32 id;
} Entry;

typedef struct {
    s32 base;
    s32 count;
    s8 status;
} List;

typedef void (*Apply)(void **, void *, s32, s32, s128);

void func_0028552C(void *, s128, void *, u8, f32);
void func_0044BE94(s32 *);

void func_00614C60(void *self)
{
    List list;
    s32 index;

    if (M2C_FIELD(self, s32 *, 0x188) == 1 || M2C_FIELD(self, u8 *, 0x1F4)) {
        func_0028552C(&list, M2C_FIELD(self, s128 *, 0x30), self, 1, 10.0f);
        index = 0;
        if (list.count > 0) {
            do {
                Entry *item = (Entry *)((index << 3) + list.base);
                void **target = item->target;
                ++index;
                M2C_FIELD(*target, Apply *, 0x14)(target, self, 0, item->id,
                                                  M2C_FIELD(self, s128 *, 0x30));
            } while (index < list.count);
        }
        func_0044BE94(&list.base);
    }
}
