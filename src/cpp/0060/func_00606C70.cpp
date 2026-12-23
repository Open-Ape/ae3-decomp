#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

/* Names are two quadwords. A null name is skipped before appending to the list. */
struct ListName {
    s128 lo, hi;
    bool empty() const {
        return equal(lo, 0) && equal(hi, 0);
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
void *entities_find_0020B150(const ListName &);
void func_005CDDF8(void *, void **);

void func_00606C70(NameListOwner *self)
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
            void *item = entities_find_0020B150(name);
            func_005CDDF8(self->list, &item);
        }
    }
}
}
