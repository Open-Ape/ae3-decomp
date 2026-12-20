#include "common.h"

/* A slot holds a pointer and a 16-bit generation. Index 128 denotes failure. */
struct Slot {
    void *object;
    u16 generation;
};
struct Pool { Slot **slots; };
struct Stats {
    u8 pad[0x20];
    u32 available;
    u8 tail[12];
};
extern "C" {
extern s32 D_0063D578;
extern void *D_0063D56C;
void func_001019B8(Stats *);
void *func_0015FDB0(void *, const void *);
void *func_001657F8(u32);
void func_001637C4(void *, void *, void *);
}

extern "C" u16 func_00164B08(Pool *self, const void *key, void *arg)
{
    if (D_0063D578 >= 128)
        return 128;
    Stats stats;
    func_001019B8(&stats);
    if (stats.available < 0x4000)
        return 128;
    void *data = func_0015FDB0(D_0063D56C, key);
    if (!data)
        return 128;

    s32 index = -1;
    for (s32 i = 0; i < 128; ++i) {
        if (!(*self->slots)[i].object) {
            index = i;
            break;
        }
    }
    if (index < 0)
        return 128;
    void *object = func_001657F8(0x140);
    if (!object)
        return 128;
    func_001637C4(object, data, arg);
    Slot &slot = (*self->slots)[index];
    Slot entry;
    entry.object = object;
    entry.generation = slot.generation + 1;
    slot = entry;
    ++D_0063D578;
    return (u16)index;
}
