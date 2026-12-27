#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

/* Names are two quadwords. A null name is skipped before appending to the list. */
struct ListName {
    s128 lo, hi;
    bool empty() const {
        return emptyName(lo) && emptyName(hi);
    }
};
struct NameListConfig {
    u8 pad[0x470];
    ListName names[4];
};
struct NameListOwner {
    u8 pad[0x14];
    NameListConfig *config;
    u8 pad18[0x28];
    u8 list[1];
};

extern "C" {
void *entities_findByName(const ListName &);
void vector_pushBack_Entity(void *, void **);

/* Finds the up to four dash balls that come after this one; called once in the first frame. */
void State_dash_ball_findNextBalls(NameListOwner *self)
{
    for (s32 i = 0; i < 4; ++i) {
        ListName name;
        if (i == 0)
            name = self->config->names[0];
        else if (i == 1)
            name = self->config->names[1];
        else if (i == 2)
            name = self->config->names[2];
        else if (i == 3)
            name = self->config->names[3];
        else
            name.hi = name.lo = 0;
        if (!name.empty()) {
            void *item = entities_findByName(name);
            vector_pushBack_Entity(self->list, &item);
        }
    }
}
}
