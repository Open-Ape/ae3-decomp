#include "common.h"

struct Item {
    virtual ~Item();
    u8 fields[0x50 - 4];
};
struct Vector {
    void *allocator;
    Item *start;
    Item *finish;
    Item *capacity;
};
extern "C" void func_0036EDE8(void *);
extern "C" s32 func_0051DBD8(s32, s32, s32, s32);

extern "C" void func_0051D820(Vector *self, u32 count)
{
    if ((u32)(self->capacity - self->start) < count) {
        u32 size = self->finish - self->start;
        Item *data = (Item *)func_0051DBD8((s32)self, count, (s32)self->start, (s32)self->finish);
        Item *end = self->finish;
        for (Item *p = self->start; p != end; ++p)
            p->~Item();
        if (self->start)
            func_0036EDE8(self->start);
        self->start = data;
        self->finish = data + size;
        self->capacity = data + count;
    }
}
