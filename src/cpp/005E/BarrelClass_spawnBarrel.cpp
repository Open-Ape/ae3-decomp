#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
};

struct Config {
    u8 pad[0xC0];
    Name choices[4], first, second, test;
    f32 x, y, unused, z;
    bool flag;
    f32 scale;
    Name last;
    f32 time;
    u8 pad1E4[0x10];
    s32 limit;
};
static inline bool unnamed(Config *config)
{
    bool r = false;
    if (emptyName(config->test.lo))
        r = emptyName(config->test.hi);
    return r;
}
struct Self {
    u8 pad[0x14];
    Config *config;
    u8 pad18[0x2C];
    s32 count;
};
struct Record {
    Name initial, name, first, second, choice;
    f32 x, y, z;
    bool flag;
    f32 scale;
    Name last;
    f32 time;
};

extern "C" {
s32 sprintf(char *, const char *, ...);
extern char D_0071A068[];
extern u8 gameRandom[];
void BarrelEntitySettings_construct(Record *);
void Octaword_fromText(Name *, const char *);
s32 Random_int(void *, s32, s32);
s32 BarrelEntity_create(Record *);
s32 isTriggerOn(const Name &);

/* Makes the next barrel with a running number and one of up to four paths chosen at random, but only while the trigger
 * of the settings allows it. */
s32 BarrelClass_spawnBarrel(Self *self)
{
    /* matching device: reserve the first name slot before the shared key. */
    Name spare;
    Name key;
    Record r;
    char buf[64];
    s32 ready;
    if (unnamed(self->config)) {
        ready = 1;
    } else {
        key = self->config->test;
        ready = isTriggerOn(key);
    }
    if ((u8)ready) {
        BarrelEntitySettings_construct(&r);
        sprintf(buf, D_0071A068, self->count++);
        Octaword_fromText(&key, buf);
        r.name = key;
        Config *config = self->config;
        r.first = config->first;
        r.second = config->second;
        r.x = config->x;
        r.y = config->y;
        r.z = config->z;
        r.time = config->time;
        /* The limit is read before the flag and scale are stored (order of the loads in retail). */
        s32 limit = config->limit;
        r.flag = config->flag;
        r.scale = config->scale;
        r.last = config->last;
        s32 i = Random_int(gameRandom, 0, limit);
        const Name *choice;
        if (i == 0)
            choice = &self->config->choices[0];
        else if (i == 1)
            choice = &self->config->choices[1];
        else if (i == 2)
            choice = &self->config->choices[2];
        else if (i == 3)
            choice = &self->config->choices[3];
        else
            choice = &self->config->choices[0];
        r.choice = *choice;
        return BarrelEntity_create(&r);
    }
    return 0;
}
}
