/* matching device: -Os -G0 -fno-strict-aliasing --param max-pending-list-length=12 preserves the load and store order. */
#include "common.h"
#include "m2c_macros.h"
void func_003579F4(void *, s32);
void func_005B33F0(void *);
void func_006271F8(void **);
extern u8 D_00742308;

void func_00357C84(void *self) {
    /* matching device: preserve the alignment of the local buffer. */
    u8 iterator[0x10] __attribute__((aligned(16)));
    s32 current;
    s32 previous;
    s32 first;
    s32 block;
    s32 cursor;
    s32 end;
    s32 last;
    void *map;
    void *queue;

    queue = self;
    s32 guard = D_00742308;
    /* matching device: test the guard after saving the queue pointer. */
    __asm__("" : "+r"(guard));
    if (guard == 0) {
        current = M2C_FIELD(self, s32 *, 0x50);
        if (current != M2C_FIELD(self, s32 *, 0x40)) {
            map = M2C_FIELD(self, void **, 0x5C);
            first = M2C_FIELD(self, s32 *, 0x54);
            M2C_FIELD(iterator, s32 *, 0x0) = current;
            M2C_FIELD(iterator, s32 *, 0x8) = M2C_FIELD(self, s32 *, 0x58);
            M2C_FIELD(iterator, s32 *, 0x4) = first;
            M2C_FIELD(iterator, void **, 0xC) = map;
            if (current == first) {
                {
                    /* matching device: stage the value before releasing t6. */
                    register __typeof__(block) staged asm("t6") = M2C_FIELD(map, s32 *, -4);
                    block = staged;
                }
                void *node = map - 4;
                /* matching device: write the node after loading its block start. */
                __asm__("sw %1,%0" : "=m"(M2C_FIELD(iterator, void **, 0xC)) : "r"(node));
                end = block + 0x200;
                M2C_FIELD(iterator, s32 *, 0x4) = block;
                M2C_FIELD(iterator, s32 *, 0x0) = end;
                M2C_FIELD(iterator, s32 *, 0x8) = end;
            }
            last = M2C_FIELD(iterator, s32 *, 0x0) - 4;
            M2C_FIELD(iterator, s32 *, 0x0) = last;
            func_003579F4(self, last);
            cursor = M2C_FIELD(queue, s32 *, 0x50);
            previous = cursor - 4;
            if (cursor != M2C_FIELD(queue, s32 *, 0x54)) {
                M2C_FIELD(queue, s32 *, 0x50) = previous;
                func_006271F8((void **)previous);
            } else {
                func_005B33F0(queue + 0x38);
            }
        }
    }
}
