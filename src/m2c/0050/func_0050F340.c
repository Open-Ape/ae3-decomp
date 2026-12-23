#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x34 - 0x28];
    s32 f34;
} Item50F340;

typedef struct {
    s32 id;
    Item50F340 *item;
} Entry50F340;

typedef struct {
    u8 pad0[0x24];
    u8 f24[0x34 - 0x24];
    s32 f34;
} Obj50F340;

extern Entry50F340 *func_0050ED80(Obj50F340 *self, s32 key);
extern u8 func_0050ED94(Obj50F340 *self, s32 id);
extern s32 func_0025EF28(s32 a, s32 b);
extern s32 func_0036F274(void *list, void *item);
void func_0050F340(Obj50F340 *self, s32 key, s32 kind)
{
    Entry50F340 *e = func_0050ED80(self, key);

    if (e != NULL) {
        if (kind == 0 || kind == e->item->f24) {
            func_0025EF28(self->f34, e->item->f34);
            func_0036F274(self->f24, e->item);
            func_0050ED94(self, e->id);
            /* matching device: keeps the last call from becoming a tail jump. */
            __asm__("");
        }
    }
}
