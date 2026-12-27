#include "common.h"
#include "game/entity/SaruCar2Entity.h"

/* Layout inferred from the 0x210 stride and the two fields set after each lookup. */
struct LookupName { s128 lo, hi; };
struct ModelEntry {
    u8 pad[0x20];
    s32 index;
    void *model;
    u8 pad28[0x1E8];
};

extern "C" {
extern const LookupName D_00719AC0, D_00719AE0, D_00719B00, D_00719B20, D_00719B40;
void *EntityModel_getModel(void *);
void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const LookupName &);

/* Connects the four wheels of a monkey car with the tire marks of its model; called when the car is made. */
void SaruCar2Entity_findWheelMarks(SaruCar2Entity *self)
{
    for (s32 i = 0; i < 4;) {
        ModelEntry *entry = &((ModelEntry *)self->wheels[0].data)[i];
        LookupName name;
        if (i == 0)
            name = D_00719AC0;
        else if (i == 1)
            name = D_00719AE0;
        else if (i == 2)
            name = D_00719B00;
        else if (i == 3)
            name = D_00719B20;
        else
            name = D_00719B40;
        ++i;
        /* matching device: keep the name copy and loop increment ahead of the owner lookup. */
        __asm__ volatile("" : : "r"(i), "m"(name) : "memory");
        entry->model = Model_getMarks(EntityModel_getModel(self->model));
        entry->index = LocatorSet_find(entry->model, name);
    }
}
}
